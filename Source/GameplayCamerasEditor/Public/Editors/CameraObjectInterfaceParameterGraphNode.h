// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Editors/CameraParameterGetterGraphNodeBase.h"

#include "CameraObjectInterfaceParameterGraphNode.generated.h"

class UCameraObjectInterfaceParameterBase;

/**
 * Custom graph editor node for a camera rig parameter getter.
 */
UCLASS()
class UCameraObjectInterfaceParameterGraphNode : public UCameraParameterGetterGraphNodeBase
{
	GENERATED_BODY()

public:

	/** Creates a new graph node. */
	UCameraObjectInterfaceParameterGraphNode(const FObjectInitializer& ObjInit);

	/** Finds the camera interface parameter. */
	UCameraObjectInterfaceParameterBase* GetInterfaceParameter() const;

public:

	// UEdGraphNode interface.
	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
	virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
	virtual void GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;

	// UCameraParameterGetterGraphNodeBase interface.
	virtual FEdGraphPinType GetParameterPinType() const override;
};

