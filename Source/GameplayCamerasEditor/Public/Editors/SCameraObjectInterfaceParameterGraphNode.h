// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Editors/SCameraParameterGetterGraphNodeBase.h"

class UCameraObjectInterfaceParameterGraphNode;

/**
 * Custom graph editor node widget for a camera rig parameter getter node.
 */
class SCameraObjectInterfaceParameterGraphNode : public SCameraParameterGetterGraphNodeBase
{
public:

	SLATE_BEGIN_ARGS(SCameraObjectInterfaceParameterGraphNode)
		: _GraphNode(nullptr)
	{}
		SLATE_ARGUMENT(UCameraObjectInterfaceParameterGraphNode*, GraphNode)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);
};

