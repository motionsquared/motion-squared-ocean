#pragma once
//
//  Created by Manuel MAGALHAES on 14/01/13.
//  Copyright (c) 2013 Valkaari. All rights reserved.
//
//  Modified by Kent Barber on 29 /07/22.
//  Copyright (c) 2022 GameLogicDesign Limited.All rights reserved.
//

#include "OceanSdkVersion.h"
#include "maxon/objectbase.h"
#include "maxon/vector.h"
#include "maxon/vector2d.h"



namespace OceanSimulation {
#if MAXON_API_ABI_VERSION >= 2025000
    namespace reflection = maxon::reflection;
#endif
	enum class INTERTYPE
	{
		LINEAR = 1,
		CATMULLROM
	} MAXON_ENUM_LIST(INTERTYPE);

	class OceanInterface : MAXON_INTERFACE_BASES(maxon::ObjectInterface)
	{
		MAXON_INTERFACE(OceanInterface, MAXON_REFERENCE_NORMAL, "net.motionsquared.ocean.interfaces.ocean", MAXON_IMPLEMENTATION_MODULE("net.motionsquared.ocean"));

	public:
		MAXON_METHOD maxon::Result<void> Init(maxon::Int32 oceanResolution, maxon::Float oceanSize, maxon::Float shortestWaveLength,
			maxon::Float amplitude, maxon::Float windSpeed, maxon::Float windDirection, maxon::Float alignement, maxon::Float damp,
			maxon::Int32 seed);

		MAXON_METHOD maxon::Bool NeedUpdate(const maxon::Int32 oceanResolution, const maxon::Float oceanSize, const maxon::Float shortestWaveLength,
			const maxon::Float amplitude, const maxon::Float windSpeed, const maxon::Float windDirection, const maxon::Float alignement, const maxon::Float damp,
			const maxon::Int32 seed) const;

		MAXON_METHOD maxon::Result<void>			Animate(maxon::Float currentTime, maxon::Int32 loopPeriod, maxon::Float timeScale, maxon::Float oceanDepth, maxon::Float chopAmount, maxon::Bool doDisp, maxon::Bool doChop, maxon::Bool doJacob, maxon::Bool doNormals);

		MAXON_METHOD maxon::Result<void>			EvaluatePoint(const INTERTYPE type, const maxon::Vector p, maxon::Vector &displacement, maxon::Vector &normal, maxon::Float &jMinus) const;

		MAXON_METHOD maxon::Result<void>			EvaluateUV(const INTERTYPE type, maxon::Vector2d uv, maxon::Vector &displacement, maxon::Vector &normal, maxon::Float &jMinus) const;
	};

#include "OceanSimulation_decl1.hxx"

	MAXON_DECLARATION(maxon::Class<OceanRef>, Ocean, "net.motionsquared.ocean.simulation", MAXON_IMPLEMENTATION_MODULE("net.motionsquared.ocean"));

#include "OceanSimulation_decl2.hxx"

}

