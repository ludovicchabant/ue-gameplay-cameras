// Copyright Epic Games, Inc. All Rights Reserved.

#include "Editors/SCameraObjectInterfaceParameterGraphNode.h"

#include "Editors/CameraObjectInterfaceParameterGraphNode.h"

void SCameraObjectInterfaceParameterGraphNode::Construct(const FArguments& InArgs)
{
	SCameraParameterGetterGraphNodeBase::FArguments SuperArgs;
	SuperArgs
		.GraphNode(InArgs._GraphNode);
	SCameraParameterGetterGraphNodeBase::Construct(SuperArgs);
}

