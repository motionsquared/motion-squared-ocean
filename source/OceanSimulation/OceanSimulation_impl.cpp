//
//  Created by Manuel MAGALHAES on 14/01/13.
//  Copyright (c) 2013 Valkaari. All rights reserved.
//
//  Modified by Kent Barber on 29 /07/22.
//  Copyright (c) 2022 GameLogicDesign Limited.All rights reserved.
//

#include "OceanSimulation_decl.h"

#include "maxon/matrix_nxm.h"
#include "maxon/fft.h"
#include "maxon/parallelfor.h"
#include "maxon/atomictypes.h"

#include "maxon/parallelimage.h"
#include "maxon/jobgroup.h"
#include <limits>
#include "c4d_thread.h"

namespace OceanSimulation
{
	const maxon::Float gravity = 9.81;

	static maxon::Float RandomGaussian(maxon::LinearCongruentialRandom<maxon::Float32>& random)
	{
		maxon::Float x, y, lengthsqr;
		do {
			x = random.Get11();
			y = random.Get11();
			lengthsqr = x * x + y * y;

		} while (lengthsqr >= 1.0 || lengthsqr == 0.0);

		return x * maxon::Sqrt(-2.0_f * maxon::Log2(lengthsqr) / lengthsqr); // ILM
	}

	template<typename T>
	static inline T const LinearInterpolation(const T a, const T b, const T f)
	{
		return a + (b - a)*f;
	}

	template<typename T>
	static inline T CatmullRomInterpolation(T p0, T p1, T p2, T p3, T f)
	{
		return 0.5 *((2 * p1) + (-p0 + p2) * f + (2 * p0 - 5 * p1 + 4 * p2 - p3) * f*f + (-p0 + 3 * p1 - 3 * p2 + p3) * f*f*f);
	}

	class OceanImplementation : public maxon::Component<OceanImplementation, OceanInterface>
	{
		MAXON_COMPONENT();
	public:

		MAXON_METHOD maxon::Result<void> Init(maxon::Int32 oceanResolution, maxon::Float oceanSize, maxon::Float shortestWaveLength,
			maxon::Float amplitude, maxon::Float windSpeed, maxon::Float windDirection, maxon::Float alignement, maxon::Float damp,
			maxon::Int32 seed)

		{
			iferr_scope;

			M_ = N_ = oceanResolution;
			Lx_ = Lz_ = oceanSize;
			l_ = shortestWaveLength;
			A_ = amplitude;
			V_ = windSpeed;
			alignement_ = alignement;
			dampReflect_ = damp;
			seed_ = seed;

			kv_.Resize(M_, N_) iferr_return;
			km_.Resize(M_, N_) iferr_return;
			h0_.Resize(M_, N_) iferr_return;
			h0_minus_.Resize(M_, N_) iferr_return;
			htilda_.Resize(M_, N_) iferr_return;
			fftin_.Resize(M_, N_) iferr_return;
			foam_.Resize(M_, N_) iferr_return;
			jMinus_.Resize(M_, N_) iferr_return;
			dispX_.Resize(M_, N_) iferr_return;
			dispY_.Resize(M_, N_) iferr_return;
			dispZ_.Resize(M_, N_) iferr_return;
			normX_.Resize(M_, N_) iferr_return;
			normY_.Resize(M_, N_) iferr_return;
			normZ_.Resize(M_, N_) iferr_return;
			jxx_.Resize(M_, N_) iferr_return;
			jzz_.Resize(M_, N_) iferr_return;
			jxz_.Resize(M_, N_) iferr_return;


			maxon::LinearCongruentialRandom<maxon::Float32> randNumber;
			randNumber.Init(seed);

			WHat_ = GetWindDirectionNormalized(windDirection);

			for (maxon::Int32 i = 0, m_ = -M_ / 2; i < M_; i++, m_++)
			{
				for (maxon::Int32 j = 0, n_ = -N_ / 2; j < N_; j++, n_++)
				{
					maxon::Vector2d k;
					k = maxon::Vector2d(maxon::PI2 * m_ / Lx_, maxon::PI2 * n_ / Lz_);
					kv_(i, j) = k;

					km_(i, j) = k.GetLength();

					maxon::Complex<maxon::Float> rc(RandomGaussian(randNumber), RandomGaussian(randNumber));

					h0_(i, j) = rc * (maxon::Sqrt(Phillips(k)) * maxon::SQRT2_INV);
					h0_minus_(i, j) = rc * (maxon::Sqrt(Phillips(-k)) * maxon::SQRT2_INV);
				}
			}

			scaleNorm_ = CalculateNormalizedScale();
			return maxon::OK;
		};

		MAXON_METHOD maxon::Bool NeedUpdate(const maxon::Int32 oceanResolution, const maxon::Float oceanSize, const maxon::Float shortestWaveLength,
			const maxon::Float amplitude, const maxon::Float windSpeed, const maxon::Float windDirection, const maxon::Float alignement, const maxon::Float damp,
			const maxon::Int32 seed) const
		{

			if (M_ != oceanResolution || N_ != oceanResolution)
				return true;
			if (Lx_ != oceanSize || Lz_ != oceanSize)
				return true;
			if (l_ != shortestWaveLength)
				return true;
			if (A_ != amplitude)
				return true;
			if (V_ != windSpeed)
				return true;
			if (WHat_ != GetWindDirectionNormalized(windDirection))
				return true;
			if (alignement_ != alignement)
				return true;
			if (dampReflect_ != damp)
				return true;
			if (seed_ != seed)
				return true;

			return false;
		};

		MAXON_METHOD maxon::Result<void> Animate(maxon::Float currentTime, maxon::Int32 loopPeriod, maxon::Float timeScale, maxon::Float oceanDepth, maxon::Float chopAmount, maxon::Bool doDisp, maxon::Bool doChop, maxon::Bool doJacob, maxon::Bool doNormals)
		{
			iferr_scope_handler
			{
				return err;
			};


			Omega0_ = (loopPeriod > 0 && timeScale != 0.0) ? maxon::PI2 / (loopPeriod*timeScale) : 0.0;
			oceanDepth_ = oceanDepth;
			doDisp_ = doDisp;
			doNormals_ = doNormals;
			doChop_ = doChop;
			doJacob_ = doJacob;




			maxon::Int titleSize = maxon::Max<maxon::Int>(1, M_ / 8);

			auto prepareDisp = [&currentTime, &timeScale, this](maxon::Int i, maxon::Int j)
			{
				maxon::Float omega = Omega(km_(i, j));
				maxon::Complex<maxon::Float> complexOmega;
				maxon::Complex<maxon::Float> complexMinusOmega;
				complexOmega.SetExp(omega * currentTime * timeScale);
				complexMinusOmega.SetExp(-omega * currentTime * timeScale);

				htilda_(i, j) = h0_(i, j)						* complexOmega +
					h0_minus_(i, j).GetConjugate()	* complexMinusOmega;

				fftin_(i, j) = htilda_(i, j)  * scaleNorm_;
			};
			maxon::ParallelImage::Process(M_, N_, titleSize, prepareDisp);

			const maxon::FFTRef KissFFT = maxon::FFTClasses::Kiss().Create() iferr_return;
			const maxon::FFT_SUPPORT options = KissFFT.GetSupportOptions();
			if (!(options & maxon::FFT_SUPPORT::TRANSFORM_2D))
				return maxon::UnexpectedError(MAXON_SOURCE_LOCATION);

			const maxon::Float sign[2] = { 1.0 , -1.0 };

			if (doDisp_)
			{
				KissFFT.Transform2D(fftin_, dispY_, fft_flags_) iferr_return;

				auto inverSign = [&sign, this](maxon::Int32 l)
				{
					maxon::Int32 i = l / M_;
					maxon::Int32 j = maxon::Mod(l, M_);
					dispY_(i, j) *= sign[(i + j) & 1];
				};
				maxon::ParallelFor::Dynamic(0, M_ * N_, inverSign);
			}

			if (doChop_)
			{

				auto prepareChopX = [this, &chopAmount](maxon::Int i, maxon::Int j)
				{
					fftin_(i, j) = chopAmount * -scaleNorm_ * maxon::Complex<maxon::Float>(0, -1) * htilda_(i, j) *
						(km_(i, j) == 0.0 ? maxon::Complex<maxon::Float>(0, 0) : kv_(i, j).x / km_(i, j));
				};
				maxon::ParallelImage::Process(M_, N_, titleSize, prepareChopX);

				KissFFT.Transform2D(fftin_, dispX_, fft_flags_) iferr_return;


				auto prepareChopZ = [this, &chopAmount](maxon::Int i, maxon::Int j)
				{

					fftin_(i, j) = chopAmount * -scaleNorm_ * maxon::Complex<maxon::Float>(0, -1) * htilda_(i, j) *
						(km_(i, j) == 0.0 ? maxon::Complex<maxon::Float>(0, 0) : kv_(i, j).y / km_(i, j));
				};
				maxon::ParallelImage::Process(M_, N_, titleSize, prepareChopZ);
				KissFFT.Transform2D(fftin_, dispZ_, fft_flags_) iferr_return;

				auto inverSign = [&sign, this](maxon::Int32 l)
				{
					maxon::Int32 i = l / M_;
					maxon::Int32 j = maxon::Mod(l, M_);
					dispX_(i, j) *= sign[(i + j) & 1];
					dispZ_(i, j) *= sign[(i + j) & 1];
				};
				maxon::ParallelFor::Dynamic(0, M_ * N_, inverSign);
			}

			if (doJacob_)
			{
				auto prepareJXX = [this, &chopAmount](maxon::Int i, maxon::Int j)
				{

					fftin_(i, j) = chopAmount * -scaleNorm_ * htilda_(i, j) *
						(km_(i, j) == 0.0 ? maxon::Complex<maxon::Float>(0, 0) : kv_(i, j).x * kv_(i, j).x / km_(i, j));
				};
				maxon::ParallelImage::Process(M_, N_, titleSize, prepareJXX);

				KissFFT.Transform2D(fftin_, jxx_, fft_flags_) iferr_return;

				auto prepareJZZ = [this, &chopAmount](maxon::Int i, maxon::Int j)
				{
					fftin_(i, j) = chopAmount * -scaleNorm_ * htilda_(i, j) *
						(km_(i, j) == 0.0 ? maxon::Complex<maxon::Float>(0, 0) : kv_(i, j).y * kv_(i, j).y / km_(i, j));
				};
				maxon::ParallelImage::Process(M_, N_, titleSize, prepareJZZ);
				KissFFT.Transform2D(fftin_, jzz_, fft_flags_) iferr_return;

				auto prepareJXZ = [this, &chopAmount](maxon::Int i, maxon::Int j)
				{
					fftin_(i, j) = chopAmount * -scaleNorm_ * htilda_(i, j) *
						(km_(i, j) == 0.0 ? maxon::Complex<maxon::Float>(0, 0) : kv_(i, j).x * kv_(i, j).y / km_(i, j));
				};
				maxon::ParallelImage::Process(M_, N_, titleSize, prepareJXZ);
				KissFFT.Transform2D(fftin_, jxz_, fft_flags_) iferr_return;

				auto inverSign = [&sign, this](maxon::Int32 l)
				{
					maxon::Int32 i = l / M_;
					maxon::Int32 j = maxon::Mod(l, M_);
					jxx_(i, j) *= sign[(i + j) & 1];
					jzz_(i, j) *= sign[(i + j) & 1];
					jxz_(i, j) *= sign[(i + j) & 1];
				};
				maxon::ParallelFor::Dynamic(0, M_ * N_, inverSign);

				auto calculateJminus = [this](maxon::Int32 l)
				{
					maxon::Int32 i = l / M_;
					maxon::Int32 j = maxon::Mod(l, M_);

					maxon::Float a, b;
					a = jxx_(i, j) + jzz_(i, j);
					b = maxon::Sqrt((jxx_(i, j) - jzz_(i, j))*(jxx_(i, j) - jzz_(i, j)) + 4.0 * jxz_(i, j) * jxz_(i, j));

					jMinus_(i, j) = 0.5*(a - b);
				};
				maxon::ParallelFor::Dynamic(0, M_ * N_, calculateJminus);



			}

			lastFrameCompute_ = currentTime;
			return maxon::OK;
		};

		MAXON_METHOD maxon::Result<void> EvaluatePoint(const INTERTYPE type, const maxon::Vector p, maxon::Vector &displacement, maxon::Vector &normal, maxon::Float &jMinus) const
		{
			if (Lx_ == 0.0 || Lz_ == 0.0)
				return maxon::IllegalArgumentError(MAXON_SOURCE_LOCATION);

			return	self.EvaluateUV(type, maxon::Vector2d(p.x / Lx_, p.z / Lz_), displacement, normal, jMinus);
		};

		MAXON_METHOD maxon::Result<void> EvaluateUV(const INTERTYPE type, maxon::Vector2d uv, maxon::Vector &displacement, maxon::Vector &normal, maxon::Float &jMinus) const
		{
            displacement = maxon::Vector(0.0);
            normal = maxon::Vector(0.0);
            jMinus = 0.0;
			iferr_scope;

			maxon::Int32 i0, i1, j0, j1;
			maxon::Int32 ia, i2, ja, j2;
			maxon::Float frac_x, frac_z;

			uv.x = maxon::FMod(uv.x, 1.0);
			uv.y = maxon::FMod(uv.y, 1.0);

			if (uv.x < 0)
				uv.x += 1.0;
			if (uv.y < 0)
				uv.y += 1.0;

			maxon::Float uu = uv.x * M_;
			maxon::Float vv = uv.y * N_;

			i0 = maxon::SafeConvert<maxon::Int32>(maxon::Floor(uu));
			j0 = maxon::SafeConvert<maxon::Int32>(maxon::Floor(vv));

			i1 = i0 + 1;
			j1 = j0 + 1;

			frac_x = uu - i0;
			frac_z = vv - j0;

			i0 = maxon::Mod(i0, M_);
			j0 = maxon::Mod(j0, N_);

			i1 = maxon::Mod(i1, M_);
			j1 = maxon::Mod(j1, N_);

			maxon::BaseArray<maxon::Int32> points;
			points.EnsureCapacity(8) iferr_ignore("we will use append anyway");
			points.Append(i0) iferr_return;
			points.Append(i1) iferr_return;
			points.Append(j0) iferr_return;
			points.Append(j1) iferr_return;

			if (type == INTERTYPE::CATMULLROM)
			{
				ia = i0 - 1;
				i2 = i1 + 1;
				ia = ia < 0 ? ia + M_ : ia;
				i2 = i2 >= M_ ? i2 - M_ : i2;

				ja = j0 - 1;
				j2 = j1 + 1;
				ja = ja < 0 ? ja + N_ : ja;
				j2 = j2 >= N_ ? j2 - N_ : j2;

				points.Flush();
				points.Append(ia) iferr_return;
				points.Append(i0) iferr_return;
				points.Append(i1) iferr_return;
				points.Append(i2) iferr_return;
				points.Append(ja) iferr_return;
				points.Append(j0) iferr_return;
				points.Append(j1) iferr_return;
				points.Append(j2) iferr_return;
			}

			if (doDisp_)
			{
				displacement.y = Interpolation(type, dispY_, points, frac_x, frac_z);
			}

			if (doNormals_)
			{
				normal[0] = Interpolation(type, normX_, points, frac_x, frac_z);
				normal[1] = Interpolation(type, normY_, points, frac_x, frac_z);
				normal[2] = Interpolation(type, normZ_, points, frac_x, frac_z);
			}

			if (doChop_)
			{
				displacement.x = Interpolation(type, dispX_, points, frac_x, frac_z); ;
				displacement.z = Interpolation(type, dispZ_, points, frac_x, frac_z); ;
			}
			else
			{
				displacement.x = 0.0;
				displacement.z = 0.0;
			}

			if (doJacob_)
			{
				jMinus = Interpolation(type, jMinus_, points, frac_x, frac_z);
			}

			return maxon::OK;
		};

	private:
		maxon::Int32									LT_ = {};
		maxon::Float									Omega0_ = {};
		maxon::Int32									M_ = {};
		maxon::Int32									N_ = {};
		maxon::Float									Lx_ = {};
		maxon::Float									Lz_ = {};
		maxon::Float									l_ = {};
		maxon::Float									A_ = {};
		maxon::Float									V_ = {};
		maxon::Vector2d									WHat_;
		maxon::Float									CA_ = {};
		maxon::Float									oceanDepth_ = {};
		maxon::Int32									seed_ = {};

		maxon::MatrixNxM<maxon::Vector2d>				kv_;
		maxon::MatrixNxM<maxon::Float>					km_;


		maxon::Float									alignement_ = {};
		maxon::Float									dampReflect_ = {};
		maxon::Float									scaleNorm_ = {};


		maxon::Bool										doDisp_ = {};
		maxon::Bool										doChop_ = {};
		maxon::Bool										doNormals_ = {};
		maxon::Bool										doJacob_ = {};

		maxon::MatrixNxM<maxon::Complex<maxon::Float>>	h0_;
		maxon::MatrixNxM<maxon::Complex<maxon::Float>>	h0_minus_;
		maxon::MatrixNxM<maxon::Complex<maxon::Float>>	htilda_;
		maxon::MatrixNxM<maxon::Complex<maxon::Float>>	fftin_;

		maxon::MatrixNxM<maxon::Float>					dispX_;
		maxon::MatrixNxM<maxon::Float>					dispY_;
		maxon::MatrixNxM<maxon::Float>					dispZ_;

		maxon::MatrixNxM<maxon::Float>					normX_;
		maxon::MatrixNxM<maxon::Float>					normY_;
		maxon::MatrixNxM<maxon::Float>					normZ_;

		maxon::MatrixNxM<maxon::Float>					jxx_;
		maxon::MatrixNxM<maxon::Float>					jzz_;
		maxon::MatrixNxM<maxon::Float>					jxz_;

		maxon::MatrixNxM<maxon::Float>					foam_;
		maxon::MatrixNxM<maxon::Float>					jMinus_;
		maxon::Float									lastFrameCompute_ = {};

		const  maxon::FFT_FLAGS fft_flags_ = maxon::FFT_FLAGS::CALC_INVERSE;

		maxon::Float Omega(maxon::Float k)
		{
			maxon::Float omegaK = maxon::Sqrt(gravity * k  * maxon::Tanh(k * oceanDepth_));
			return Omega0_ > 0.0 ? maxon::Floor(omegaK / Omega0_) * Omega0_ : omegaK;
		};

		maxon::Float Phillips(maxon::Vector2d k)
		{
			maxon::Float k2 = k.GetSquaredLength();
			maxon::Vector2d knorm = k.GetNormalized();
			if (k2 == 0.0)
				return 0.0;
			maxon::Float L = maxon::Sqr(V_) / gravity;
			maxon::Float k4 = maxon::Sqr(k2);
			maxon::Float dot_k_wHat = knorm.x*WHat_.x + knorm.y * WHat_.y;


			if (dot_k_wHat < 0.0)
				dot_k_wHat *= maxon::Clamp01(1.0 - dampReflect_);

			return A_ * maxon::Exp(-1.0 / (k2 * maxon::Sqr(L)) - k2 * maxon::Sqr(l_)) / k4 * maxon::Pow(maxon::Abs(dot_k_wHat), alignement_);  // from houdini
		};



		maxon::Float Interpolation(const INTERTYPE type, const maxon::MatrixNxM<maxon::Float> &m, const maxon::BaseArray<maxon::Int32> &pointIndex, const maxon::Float f1, const maxon::Float  f2) const
		{
			switch (type)
			{
				case  INTERTYPE::LINEAR:
				{
					if (pointIndex.GetCount() < 4)
						return 1.0;

					maxon::Int32 i0, i1, j0, j1;

					i0 = pointIndex[0];
					i1 = pointIndex[1];
					j0 = pointIndex[2];
					j1 = pointIndex[3];

					return LinearInterpolation(
						LinearInterpolation(m(i0, j0), m(i1, j0), f1),
						LinearInterpolation(m(i0, j1), m(i1, j1), f1),
						f2
					);
				}

				case INTERTYPE::CATMULLROM:
				{
					if (pointIndex.GetCount() < 8)
						return 1.0;

					maxon::Int32 i0, i1, i2, i3, j0, j1, j2, j3;
					i0 = pointIndex[0];
					i1 = pointIndex[1];
					i2 = pointIndex[2];
					i3 = pointIndex[3];

					j0 = pointIndex[4];
					j1 = pointIndex[5];
					j2 = pointIndex[6];
					j3 = pointIndex[7];

					return CatmullRomInterpolation(
						CatmullRomInterpolation(m(i0, j0), m(i1, j0), m(i2, j0), m(i3, j0), f1),
						CatmullRomInterpolation(m(i0, j1), m(i1, j1), m(i2, j1), m(i3, j1), f1),
						CatmullRomInterpolation(m(i0, j2), m(i1, j2), m(i2, j2), m(i3, j2), f1),
						CatmullRomInterpolation(m(i0, j3), m(i1, j3), m(i2, j3), m(i3, j3), f1),
						f2
					);
				}
				default:
					return 0.0;
			}
		};

		maxon::Float CalculateNormalizedScale()
		{
			maxon::Float res = 1.0;

			iferr_scope_handler
			{
				DiagnosticOutput("Error: @", err);
				return res;
			};

			maxon::Complex<maxon::Float> complexOmega(1, 0);
			maxon::Complex<maxon::Float> complexMinusOmega(1, 0);

			auto prepareFFTIN = [this, &complexOmega, &complexMinusOmega](maxon::Int32 l)
			{
				maxon::Int32 i = l / M_;
				maxon::Int32 j = maxon::Mod(l, M_);
				fftin_(i, j) = h0_(i, j) * complexOmega +
					h0_minus_(i, j).GetConjugate()	* complexMinusOmega;
			};

			maxon::ParallelFor::Dynamic(0, M_ * N_, prepareFFTIN);

			const maxon::FFTRef KissFFT = maxon::FFTClasses::Kiss().Create() iferr_return;
			const maxon::FFT_SUPPORT options = KissFFT.GetSupportOptions();
			if (!(options & maxon::FFT_SUPPORT::TRANSFORM_2D))
				return res;

			KissFFT.Transform2D(fftin_, dispY_, fft_flags_) iferr_return;

			maxon::Float maxHeight = 0.0;

			for (maxon::Int32 i = 0; i < dispY_.GetXCount(); i++)
				for (maxon::Int32 j = 0; j < dispY_.GetYCount(); j++)
					maxHeight = maxon::Max(maxHeight, maxon::Abs(dispY_(i, j)));

			if (maxHeight == 0.0)
				maxHeight = 0.00001;
			res = A_ / maxHeight;

			return res;
		};

		maxon::Result<void> ComputeEigen(const maxon::Float &jxx, const maxon::Float &jzz, const maxon::Float &jxz, maxon::Float &jMinus) const
		{
			maxon::Float a, b;
			a = jxx + jzz;
			b = maxon::Sqrt((jxx - jzz)*(jxx - jzz) + 4.0 * jxz * jxz);

			jMinus = 0.5*(a - b);

			return maxon::OK;
		};

		maxon::Vector2d				GetWindDirectionNormalized(const maxon::Float windDirection) const
		{
			maxon::Vector2d windVector = maxon::Vector2d(maxon::Cos(windDirection), - maxon::Sin(windDirection));
			windVector.Normalize();
			return windVector;
		}

	};

	MAXON_COMPONENT_CLASS_REGISTER(OceanImplementation, Ocean);

}
