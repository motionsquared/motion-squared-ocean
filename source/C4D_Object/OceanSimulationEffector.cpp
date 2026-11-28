// Cinema 4D ocean port: Manuel Magalhaes / Valkaari (2010-2013).
// Copyright 2022 GameLogicDesign Limited. Kent Barber's HOT4D baseline.
// C4D 2026 API adaptation incorporates work from Aitidi/HOT4D-C4D2026Plus.
// Motion Squared modifications (2026): compatibility, masks, undo and build integration.
// Distributed under GNU GPL v2; see LICENSE.txt and THIRD-PARTY-NOTICES.md.

#include "c4d.h"
#include "main.h"
#include "c4d_symbols.h"

#include "description/OceanDescription.h"
#include "OceanSimulation/OceanSimulation_decl.h"

#include "OceanSimulationEffector.h"

namespace
{
void ReadOceanParameter(const GeListNode& node, Int32 id, GeData& value)
{
#if MAXON_API_ABI_VERSION < 2023904
	const BaseContainer* container = static_cast<const BaseObject&>(node).GetDataInstance();
	if (container)
		value = container->GetData(id);
#else
	node.GetParameter(CreateDescID(id), value, DESCFLAGS_GET::NONE);
#endif
}
}

#if MAXON_API_ABI_VERSION < 2023904
Bool OceanSimulationEffector::GetDEnabling(GeListNode* node, const DescID& id, const GeData& t_data, DESCFLAGS_ENABLE flags, const BaseContainer* itemdesc)
#else
Bool OceanSimulationEffector::GetDEnabling(const GeListNode* node, const DescID& id, const GeData& t_data, DESCFLAGS_ENABLE flags, const BaseContainer* itemdesc) const
#endif
{
	if (id[0].id == OD_CURRENTTIME)
	{
		// current Time have to be disable if auto anim is on
		GeData data;
		ReadOceanParameter(*node, OD_AUTO_ANIM_TIME, data);
		return !data.GetBool();
	}

	return SUPER::GetDEnabling(node, id, t_data, flags, itemdesc);

}

// Int32 	OceanSimulationEffector::GetEffectorFlags()
// {
//
//	// don't work as i want =)
//	return  EFFECTORFLAGS_TIMEDEPENDENT;
// }

#if MAXON_API_ABI_VERSION < 2023904
Bool OceanSimulationEffector::AddToExecution(BaseObject* op, PriorityList* list)
{
	list->Add(op, EXECUTIONPRIORITY_EXPRESSION, EXECUTIONFLAGS::NONE);
	return true;
}
#endif

EXECUTIONRESULT 	OceanSimulationEffector::Execute(BaseObject *op, BaseDocument *doc, BaseThread *bt, Int32 priority, EXECUTIONFLAGS flags)
{

	if (priority != EXECUTIONPRIORITY_EXPRESSION)
		return EXECUTIONRESULT::OK;

	maxon::Bool doAutoTime;

	GeData							uiData;
	ReadOceanParameter(*op, OD_AUTO_ANIM_TIME, uiData);
	doAutoTime = uiData.GetBool();

	if (doAutoTime)
	{
		BaseTime btCurrentTime;
		maxon::Float    currentFrame;
		btCurrentTime = doc->GetTime();
		currentFrame = (maxon::Float)btCurrentTime.GetFrame(doc->GetFps());
		if (currentTime_ != currentFrame)
		{
			currentTime_ = currentFrame;
			op->SetDirty(DIRTYFLAGS::DATA);
		}
	}

	return EXECUTIONRESULT::OK;

}

#if MAXON_API_ABI_VERSION < 2023904
Bool OceanSimulationEffector::InitEffector(GeListNode* node)
#else
Bool OceanSimulationEffector::InitEffector(GeListNode* node, Bool isCloneInit)
#endif
{

	BaseObject		*op = (BaseObject*)node;
	if (!op)
		return false;

	BaseContainer *bc = op->GetDataInstance();
	if (!bc)
		return false;

#if MAXON_API_ABI_VERSION >= 2023904
	if (!isCloneInit)
#endif
	{
#if MAXON_API_ABI_VERSION < 2023904
		const auto setParameter = [bc](Int32 id, const GeData& value) { bc->SetData(id, value); };
#else
		const auto setParameter = [op](Int32 id, const GeData& value) { op->SetParameter(CreateDescID(id), value, DESCFLAGS_SET::NONE); };
#endif
		setParameter(OD_OCEAN_RESOLUTION, GeData(7));
		setParameter(OD_SEED, GeData(12345));
		setParameter(OD_OCEAN_SIZE, GeData(400.0));
		setParameter(OD_WIND_SPEED, GeData(20.0));
		setParameter(OD_WIND_DIRECTION, GeData(120.0));
		setParameter(OD_SHRT_WAVELENGHT, GeData(0.01));
		setParameter(OD_WAVE_HEIGHT, GeData(30.0));
		setParameter(OD_CHOPAMOUNT, GeData(0.5));
		setParameter(OD_DAMP_REFLECT, GeData(1.0));
		setParameter(OD_WIND_ALIGNMENT, GeData(1.0));
		setParameter(OD_OCEAN_DEPTH, GeData(200.0));
		setParameter(OD_CURRENTTIME, GeData(0.0));
		setParameter(OD_TIMELOOP, GeData(90));
		setParameter(OD_TIMESCALE, GeData(0.5));
		setParameter(OD_AUTO_ANIM_TIME, GeData(true));
		setParameter(OD_DO_CATMU_INTER, GeData(false));
		setParameter(OD_DO_JACOBIAN, GeData(false));
		setParameter(OD_DO_CHOPYNESS, GeData(true));
		setParameter(OD_PSEL_THRES, GeData(0.1));
		setParameter(OD_JACOB_THRES, GeData(0.5));
		setParameter(OD_FOAM_THRES, GeData(0.03));

		bc->SetFloat(ID_MG_BASEEFFECTOR_MINSTRENGTH, -1.0);
		bc->SetBool(ID_MG_BASEEFFECTOR_POSITION_ACTIVE, true);
		bc->SetVector(ID_MG_BASEEFFECTOR_POSITION, Vector(50.0));
	}

	iferr_scope_handler{
		err.DiagOutput();

		return false;
	};

	if (oceanSimulationRef_ == nullptr)
	{

		oceanSimulationRef_ = OceanSimulation::Ocean().Create() iferr_return;
	}

	return true;
}

#if MAXON_API_ABI_VERSION < 2023904
void OceanSimulationEffector::InitPoints(BaseObject* op, BaseObject* gen, BaseDocument* doc, EffectorDataStruct* data, MoData* md, BaseThread* thread)
{
	iferr_scope_handler
	{
		err.DiagOutput();
		return;
	};

	InitializePoints(op, doc) iferr_return;
}
#else
maxon::Result<maxon::GenericData> OceanSimulationEffector::InitPoints(const BaseObject* op, const BaseObject* gen, const BaseDocument* doc, const EffectorDataStruct& data, MoData* md, BaseThread* thread) const
{
	iferr_scope;
	InitializePoints(op, doc) iferr_return;
	return maxon::GenericData();
}
#endif

maxon::Result<void> OceanSimulationEffector::InitializePoints(const BaseObject* op, InitPointsDocument* doc) const
{
	iferr_scope;

	const BaseContainer* bc = op->GetDataInstance();
	if (!bc)
		return maxon::OK;

	if (oceanSimulationRef_ == nullptr)
	{
		oceanSimulationRef_ = OceanSimulation::Ocean().Create() iferr_return;
	}

	maxon::Float					oceanSize, windSpeed, windDirection, shrtWaveLenght, waveHeight, chopAmount, dampReflection, windAlign, oceanDepth, timeScale;
	maxon::Int32					oceanResolution, seed, timeLoop;
	maxon::Bool						doChopyness, doAutoTime;

	GeData							uiData;
	ReadOceanParameter(*op, OD_OCEAN_RESOLUTION, uiData);
	oceanResolution = 1 << uiData.GetInt32();

	ReadOceanParameter(*op, OD_OCEAN_SIZE, uiData);
	oceanSize = uiData.GetFloat();

	ReadOceanParameter(*op, OD_SHRT_WAVELENGHT, uiData);
	shrtWaveLenght = uiData.GetFloat();

	ReadOceanParameter(*op, OD_WAVE_HEIGHT, uiData);
	waveHeight = uiData.GetFloat();

	ReadOceanParameter(*op, OD_WIND_SPEED, uiData);
	windSpeed = uiData.GetFloat();

	ReadOceanParameter(*op, OD_WIND_DIRECTION, uiData);
	windDirection = DegToRad(uiData.GetFloat());

	ReadOceanParameter(*op, OD_WIND_ALIGNMENT, uiData);
	windAlign = uiData.GetFloat();

	ReadOceanParameter(*op, OD_DAMP_REFLECT, uiData);
	dampReflection = uiData.GetFloat();

	ReadOceanParameter(*op, OD_SEED, uiData);
	seed = uiData.GetInt32();

	ReadOceanParameter(*op, OD_OCEAN_DEPTH, uiData);
	oceanDepth = uiData.GetFloat();

	ReadOceanParameter(*op, OD_CHOPAMOUNT, uiData);
	chopAmount = uiData.GetFloat();

	ReadOceanParameter(*op, OD_TIMELOOP, uiData);
	timeLoop = uiData.GetInt32();

	ReadOceanParameter(*op, OD_TIMESCALE, uiData);
	timeScale = uiData.GetFloat();

	ReadOceanParameter(*op, OD_AUTO_ANIM_TIME, uiData);
	doAutoTime = uiData.GetBool();

	if (doAutoTime) currentTime_ = doc->GetTime().GetFrame(doc->GetFps());
	if (!doAutoTime)
	{
		ReadOceanParameter(*op, OD_CURRENTTIME, uiData);
		currentTime_ = uiData.GetFloat();
	}

	ReadOceanParameter(*op, OD_DO_CHOPYNESS, uiData);
	doChopyness = uiData.GetBool();

	if (oceanSimulationRef_.NeedUpdate(oceanResolution, oceanSize, shrtWaveLenght, waveHeight, windSpeed, windDirection, windAlign, dampReflection, seed))
	{
		oceanSimulationRef_.Init(oceanResolution, oceanSize, shrtWaveLenght, waveHeight, windSpeed, windDirection, windAlign, dampReflection, seed) iferr_return;
	}

	oceanSimulationRef_.Animate(currentTime_, timeLoop, timeScale, oceanDepth, chopAmount, true, doChopyness, false, false) iferr_return;

	return maxon::OK;
}

maxon::Result<void> OceanSimulationEffector::EvaluatePoint(const BaseObject* op, const maxon::Vector p, maxon::Vector &displacement) const
{
	iferr_scope;

	maxon::Float waveHeight;
	maxon::Bool doCatmuInter;

	GeData							uiData;
	ReadOceanParameter(*op, OD_WAVE_HEIGHT, uiData);
	waveHeight = uiData.GetFloat();

	ReadOceanParameter(*op, OD_DO_CATMU_INTER, uiData);
	doCatmuInter = uiData.GetBool();

	OceanSimulation::INTERTYPE interType = OceanSimulation::INTERTYPE::LINEAR;
	if (doCatmuInter)
		interType = OceanSimulation::INTERTYPE::CATMULLROM;

	maxon::Vector normal;
	maxon::Float jMinus;
	oceanSimulationRef_.EvaluatePoint(interType, p, displacement, normal, jMinus) iferr_return;
	if (!CompareFloatTolerant(waveHeight, 0.0))
		displacement /= waveHeight; // scale down the result by the wavelegnth so the result should be beetween -1 and 1
	// jMinus /= waveHeight;
	return  maxon::OK;
}

#if MAXON_API_ABI_VERSION < 2023904
void OceanSimulationEffector::CalcPointValue(BaseObject* op, BaseObject* gen, BaseDocument* doc, EffectorDataStruct* data, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight)
#else
void OceanSimulationEffector::CalcPointValue(const BaseObject* op, const BaseObject* gen, const BaseDocument* doc, const EffectorDataStruct& data, const maxon::GenericData& extraData, MutableEffectorDataStruct& mdata, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight) const
#endif
{
	iferr_scope_handler
	{
		err.DbgStop();
		return;
	};
	maxon::Vector disp;

	EvaluatePoint(op, globalpos, disp) iferr_return;

#if MAXON_API_ABI_VERSION < 2023904
	// The R25 NoiseEffector SDK example exposes this array as EffectorStrengths.
	auto& strengths = *reinterpret_cast<EffectorStrengths*>(data->strengths);
#else
	auto& strengths = mdata._strengthValues;
#endif
	strengths.pos = disp;
	strengths.rot = disp;
	strengths.scale = disp;

}

#if MAXON_API_ABI_VERSION < 2023904
Vector OceanSimulationEffector::CalcPointColor(BaseObject* op, BaseObject* gen, BaseDocument* doc, EffectorDataStruct* data, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight)
#else
Vector OceanSimulationEffector::CalcPointColor(const BaseObject* op, const BaseObject* gen, const BaseDocument* doc, const EffectorDataStruct& data, const maxon::GenericData& extraData, const MutableEffectorDataStruct& mdata, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight) const
#endif
{
	iferr_scope_handler
	{
		err.DbgStop();
		return Vector(0);
	};
	maxon::Vector disp;

	EvaluatePoint(op, globalpos, disp) iferr_return;

	return disp;

}

Bool RegisterOceanSimulationEffector()
{
#if MAXON_API_ABI_VERSION == 25004
    const auto name = "Hot4D R25 Legacy Effector"_s;
#elif MAXON_API_ABI_VERSION < 2026000
    const auto name = "Hot4D Legacy Effector"_s;
#else
    const auto name = "Hot4D 2026 Legacy Effector"_s;
#endif
    if (!RegisterEffectorPlugin(MS_OCEAN_EFFECTOR_ID, name,
        OBJECT_CALL_ADDEXECUTION, OceanSimulationEffector::Alloc,
        "OOceanEffector"_s, AutoBitmap("motion-squared-effector.png"_s), 0)) return false;
#if defined(MS_OCEAN_LEGACY_COMPAT) || MAXON_API_ABI_VERSION < 2026000
    for (Int32 id : {1051489, 1057480})
    {
        if (FindPlugin(id, PLUGINTYPE::ANY)) continue;
        if (!RegisterEffectorPlugin(id, "HOT4D Legacy Effector (Motion Squared)"_s,
            OBJECT_CALL_ADDEXECUTION | PLUGINFLAG_HIDE | PLUGINFLAG_HIDEPLUGINMENU,
            OceanSimulationEffector::Alloc, id == 1051489 ? "OOceanEffectorValkaari"_s : "OOceanEffectorKent"_s,
            AutoBitmap("motion-squared-effector.png"_s), 0)) return false;
    }
#endif
    return true;
}
