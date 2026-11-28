// Cinema 4D ocean port: Manuel Magalhaes / Valkaari (2010-2013).
// Copyright 2022 GameLogicDesign Limited. Kent Barber's HOT4D baseline.
// C4D 2026 API adaptation incorporates work from Aitidi/HOT4D-C4D2026Plus.
// Motion Squared modifications (2026): compatibility, masks, undo and build integration.
// Distributed under GNU GPL v2; see LICENSE.txt and THIRD-PARTY-NOTICES.md.

#pragma once

#include "c4d.h"
#include "c4d_baseeffectordata.h"
#include "OceanSimulation/OceanSimulation_decl.h"

#if MAXON_API_ABI_VERSION >= 2025000
using namespace cinema;
#endif

class OceanSimulationEffector : public EffectorData
{
	INSTANCEOF(OceanSimulationEffector, EffectorData);
public:
#if MAXON_API_ABI_VERSION < 2023904
	virtual Bool InitEffector(GeListNode* node) override;
	virtual Bool AddToExecution(BaseObject* op, PriorityList* list) override;
	virtual void InitPoints(BaseObject* op, BaseObject* gen, BaseDocument* doc, EffectorDataStruct* data, MoData* md, BaseThread* thread) override;
	virtual void CalcPointValue(BaseObject* op, BaseObject* gen, BaseDocument* doc, EffectorDataStruct* data, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight) override;
	virtual Vector CalcPointColor(BaseObject* op, BaseObject* gen, BaseDocument* doc, EffectorDataStruct* data, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight) override;
	virtual Bool GetDEnabling(GeListNode* node, const DescID& id, const GeData& t_data, DESCFLAGS_ENABLE flags, const BaseContainer* itemdesc) override;
#else
	virtual Bool InitEffector(GeListNode* node, Bool isCloneInit) override;

	virtual maxon::Result<maxon::GenericData> InitPoints(const BaseObject* op, const BaseObject* gen, const BaseDocument* doc, const EffectorDataStruct& data, MoData* md, BaseThread* thread) const override;

	virtual void CalcPointValue(const BaseObject* op, const BaseObject* gen, const BaseDocument* doc, const EffectorDataStruct& data, const maxon::GenericData& extraData, MutableEffectorDataStruct& mdata, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight) const override;
	virtual Vector CalcPointColor(const BaseObject* op, const BaseObject* gen, const BaseDocument* doc, const EffectorDataStruct& data, const maxon::GenericData& extraData, const MutableEffectorDataStruct& mdata, Int32 index, MoData* md, const Vector& globalpos, Float fall_weight) const override;

	virtual Bool GetDEnabling(const GeListNode* node, const DescID& id, const GeData& t_data, DESCFLAGS_ENABLE flags, const BaseContainer* itemdesc) const override;
#endif

	virtual EXECUTIONRESULT Execute(BaseObject* op, BaseDocument* doc, BaseThread* bt, Int32 priority, EXECUTIONFLAGS flags) override;

	static NodeData* Alloc() { return NewObjClear(OceanSimulationEffector); }

private:
	mutable OceanSimulation::OceanRef oceanSimulationRef_; ///< the reference to the ocean simualtion
	mutable maxon::Float currentTime_ = 0.0; ///< store the current time of the animation used in check dirty

	// R21's BaseDocument::GetTime requires a mutable document pointer.
#if MAXON_API_ABI_VERSION == 21014
	using InitPointsDocument = BaseDocument;
#else
	using InitPointsDocument = const BaseDocument;
#endif

	maxon::Result<void> InitializePoints(const BaseObject* op, InitPointsDocument* doc) const;

	//----------------------------------------------------------------------------------------
	/// Evaluate the result of the simulation and return the vectors for displacemenet, normals and jacobian
	/// @param[in]  op	: the effector send for speed.
	/// @param[in]  p  :  vector of the point to evaluate (only the x and z will be taken into account
	/// @param[out]  displacement  : reference to store the displacement result

	/// @return		maxon::OK on success
	//----------------------------------------------------------------------------------------

	maxon::Result<void> EvaluatePoint(const BaseObject* op, const maxon::Vector p, maxon::Vector &displacement) const;

};

