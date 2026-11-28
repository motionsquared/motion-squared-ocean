// Cinema 4D ocean port: Manuel Magalhaes / Valkaari (2010-2013).
// Copyright 2022 GameLogicDesign Limited. Kent Barber's HOT4D baseline.
// C4D 2026 API adaptation incorporates work from Aitidi/HOT4D-C4D2026Plus.
// Motion Squared modifications (2026): compatibility, masks, undo and build integration.
// Distributed under GNU GPL v2; see LICENSE.txt and THIRD-PARTY-NOTICES.md.
#pragma once
//  wavemesh.h
//
//  Created by Manuel MAGALHAES on 14/01/13.
//  Copyright (c) 2013 Valkaari. All rights reserved.
//

#include "c4d.h"
#include "c4d_falloffdata.h"
#include "OceanSimulation/OceanSimulation_decl.h"

#if MAXON_API_ABI_VERSION >= 2025000
using namespace cinema;
#endif

class OceanSimulationDeformer : public ObjectData
{
	INSTANCEOF(OceanSimulationDeformer, ObjectData);

private:
	// This is where all the wave action takes place
	mutable maxon::Float				currentTime_ = 0.0; ///< store the current time of the animation used in check dirty
	mutable OceanSimulation::OceanRef	oceanSimulationRef_; ///< ocean reference

	// manage falloff
	mutable C4D_Falloff*			falloff_ = nullptr; ///< the falloff object to be compatible with fields.
	maxon::Int32				falloffDirtyCheck_ = 0; ///< store the checkdirty to see if the fields have changed.

	maxon::Float				MapRange(maxon::Float value, const maxon::Float min_input, const maxon::Float max_input, const maxon::Float min_output, const maxon::Float max_output) const;
	Bool						EnsureFalloff(BaseObject* op) const;
	Bool						EnsureJacobianFoamTags(BaseObject* op) const;

public:
	virtual ~OceanSimulationDeformer()
	{
		C4D_Falloff::Free(falloff_);
	}

// Cinema 4D 2024 introduced const callbacks and clone-aware initialization.
#if MAXON_API_ABI_VERSION < 2023904
	virtual Bool Init(GeListNode* node) override;
	virtual Int32 GetHandleCount(BaseObject* op) override;
	virtual Bool GetDDescription(GeListNode* node, Description* description, DESCFLAGS_DESC& flags) override;
	virtual Bool GetDEnabling(GeListNode* node, const DescID& id, const GeData& data, DESCFLAGS_ENABLE flags, const BaseContainer* itemdesc) override;
	virtual Bool CopyTo(NodeData* dest, GeListNode* snode, GeListNode* dnode, COPYFLAGS flags, AliasTrans* trn) override;
	virtual void CheckDirty(BaseObject* op, BaseDocument* doc) override;
	virtual Bool ModifyObject(BaseObject* mod, BaseDocument* doc, BaseObject* op, const Matrix& op_mg, const Matrix& mod_mg, Float lod, Int32 flags, BaseThread* thread) override;
#else
	virtual Bool Init(GeListNode* node, Bool isCloneInit) override;
	virtual Int32 GetHandleCount(const BaseObject* op) const override;
	virtual Bool GetDDescription(const GeListNode* node, Description* description, DESCFLAGS_DESC& flags) const override;
	virtual Bool GetDEnabling(const GeListNode* node, const DescID& id, const GeData& data, DESCFLAGS_ENABLE flags, const BaseContainer* itemdesc) const override;
	virtual Bool CopyTo(NodeData* dest, const GeListNode* snode, GeListNode* dnode, COPYFLAGS flags, AliasTrans* trn) const override;
	virtual void CheckDirty(BaseObject* op, const BaseDocument* doc) override;
	virtual Bool ModifyObject(const BaseObject* mod, const BaseDocument* doc, BaseObject* op, const Matrix& op_mg, const Matrix& mod_mg, Float lod, Int32 flags, BaseThread* thread) const override;
	virtual maxon::Result<Bool> GetAccessedObjects(const BaseList2D* node, METHOD_ID method, AccessedObjectsCallback& access) const override;
#endif

	virtual void GetHandle(BaseObject* op, Int32 i, HandleInfo& info) override;
	virtual void SetHandle(BaseObject* op, Int32 i, Vector p, const HandleInfo& info) override;
	virtual DRAWRESULT Draw(BaseObject* op, DRAWPASS drawpass, BaseDraw* bd, BaseDrawHelp* bh) override;
	virtual Bool AddToExecution(BaseObject* op, PriorityList* list) override;
	virtual EXECUTIONRESULT Execute(BaseObject* op, BaseDocument* doc, BaseThread* bt, Int32 priority, EXECUTIONFLAGS flags) override;
	virtual Bool Message(GeListNode* node, Int32 type, void* data) override;

	static NodeData *Alloc() { return NewObjClear(OceanSimulationDeformer); }
};
