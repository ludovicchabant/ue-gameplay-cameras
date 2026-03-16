// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Containers/UnrealString.h"
#include "Core/CameraVariableTableAllocationInfo.h"
#include "Core/ObjectTreeGraphObject.h"
#include "CoreTypes.h"
#include "Math/MathFwd.h"

#include "CameraVariableAssets.generated.h"

#define UE_API GAMEPLAYCAMERAS_API

class UCameraVariableAsset;
class UCameraVariableCollection;
struct FSoftCameraVariablePtr;

// Deprecate single-precision variables.
class UE_DEPRECATED(5.8, "Single-precision camera variables are deprecated. Please use the double precision variants.") UFloatCameraVariable;
class UE_DEPRECATED(5.8, "Single-precision camera variables are deprecated. Please use the double precision variants.") UVector2fCameraVariable;
class UE_DEPRECATED(5.8, "Single-precision camera variables are deprecated. Please use the double precision variants.") UVector3fCameraVariable;
class UE_DEPRECATED(5.8, "Single-precision camera variables are deprecated. Please use the double precision variants.") UVector4fCameraVariable;
class UE_DEPRECATED(5.8, "Single-precision camera variables are deprecated. Please use the double precision variants.") URotator3fCameraVariable;
class UE_DEPRECATED(5.8, "Single-precision camera variables are deprecated. Please use the double precision variants.") UTransform3fCameraVariable;

/**
 * The base asset class for all camera variables.
 */
UCLASS(MinimalAPI, Abstract)
class UCameraVariableAsset : public UObject
{
	GENERATED_BODY()

public:

	UE_API UCameraVariableAsset(const FObjectInitializer& ObjectInit);

	UE_API FCameraVariableID GetVariableID() const;

	UE_API FCameraVariableDefinition GetVariableDefinition() const;

	const FGuid& GetGuid() const { return Guid; }

	virtual ECameraVariableType GetVariableType() const PURE_VIRTUAL(UCameraVariableAsset::GetVariableType, return ECameraVariableType::Boolean;);
	virtual const uint8* GetDefaultValuePtr() const PURE_VIRTUAL(UCameraVariableAsset::GetDefaultValuePtr, return nullptr;);

#if WITH_EDITORONLY_DATA
	UE_API FString GetDisplayName() const;
#endif  // WITH_EDITORONLY_DATA

#if WITH_EDITOR
	UE_API FText GetDisplayText() const;

	virtual FString FormatDefaultValue() const PURE_VIRTUAL(UCameraVariableAsset::FormatDefaultValue, return FString(););
#endif  // WITH_EDITOR

	UE_API FSoftCameraVariablePtr GetSoftPointer() const;

public:

	// UObject interface
	UE_API virtual void PostLoad() override;
	UE_API virtual void PostInitProperties() override;
	UE_API virtual void PostDuplicate(EDuplicateMode::Type DuplicateMode) override;

public:

#if WITH_EDITORONLY_DATA
	/** The name of the variable. */
	UPROPERTY()
	FString DisplayName;
#endif  // WITH_EDITORONLY_DATA

	/** Whether this variable auto-resets to its default value every frame. */
	UPROPERTY(EditAnywhere, Category=Camera)
	bool bAutoReset = false;

	/**
	 * Whether this variable should be pre-blended.
	 *
	 * Pre-blending means that if two blending camera rigs share this variable, 
	 * each of their values will be blended in a first evaluation pass, and then
	 * both camera rigs will evaluate with the same blended value.
	 */
	UPROPERTY(EditAnywhere, Category=Camera)
	bool bIsPreBlended = false;

	/** Whether this variable is private and shouldn't be propagated with evaluation results. */
	UPROPERTY()
	bool bIsPrivate = false;

private:

	UPROPERTY()
	FGuid Guid;
};

/** Boolean camera variable. */
UCLASS(MinimalAPI)
class UBooleanCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = bool;

	static const ECameraVariableType VariableType = ECameraVariableType::Boolean;

	bool GetDefaultValue() const { return bDefaultValue; }
	void SetDefaultValue(bool bInValue) { bDefaultValue = bInValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Boolean; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&bDefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return LexToString(bDefaultValue); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	bool bDefaultValue = false;
};

/** Integer camera variable. */
UCLASS(MinimalAPI)
class UInteger32CameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = int32;

	static const ECameraVariableType VariableType = ECameraVariableType::Integer32;

	int32 GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(int32 InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Integer32; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return LexToString(DefaultValue); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	int32 DefaultValue = 0;
};

/** Float camera variable. */
UCLASS(MinimalAPI, meta=(DeprecatedCameraVariable))
class UFloatCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = float;

	static const ECameraVariableType VariableType = ECameraVariableType::Float;

	float GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(float InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Float; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return LexToString(DefaultValue); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	float DefaultValue = 0.f;
};

/** Double camera variable. */
UCLASS(MinimalAPI)
class UDoubleCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = double;

	static const ECameraVariableType VariableType = ECameraVariableType::Double;

	double GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(double InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Double; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return LexToString(DefaultValue); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	double DefaultValue = 0.0;
};

/** Vector2f camera variable. */
UCLASS(MinimalAPI, meta=(DeprecatedCameraVariable))
class UVector2fCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FVector2f;

	static const ECameraVariableType VariableType = ECameraVariableType::Vector2f;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FVector2f& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Vector2f; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FVector2f DefaultValue;
};

/** Vector2d camera variable. */
UCLASS(MinimalAPI)
class UVector2dCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FVector2d;

	static const ECameraVariableType VariableType = ECameraVariableType::Vector2d;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FVector2d& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Vector2d; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FVector2D DefaultValue;
};

/** Vector3f camera variable. */
UCLASS(MinimalAPI, meta=(DeprecatedCameraVariable))
class UVector3fCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FVector3f;

	static const ECameraVariableType VariableType = ECameraVariableType::Vector3f;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FVector3f& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Vector3f; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FVector3f DefaultValue;
};

/** Vector3d camera variable. */
UCLASS(MinimalAPI)
class UVector3dCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FVector3d;

	static const ECameraVariableType VariableType = ECameraVariableType::Vector3d;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FVector3d& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Vector3d; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FVector3d DefaultValue;
};

/** Vector4f camera variable. */
UCLASS(MinimalAPI, meta=(DeprecatedCameraVariable))
class UVector4fCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FVector4f;

	static const ECameraVariableType VariableType = ECameraVariableType::Vector4f;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FVector4f& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Vector4f; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FVector4f DefaultValue;
};

/** Vector4d camera variable. */
UCLASS(MinimalAPI)
class UVector4dCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FVector4d;

	static const ECameraVariableType VariableType = ECameraVariableType::Vector4d;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FVector4d& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Vector4d; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FVector4d DefaultValue;
};

/** Rotator3f camera variable. */
UCLASS(MinimalAPI, meta=(DeprecatedCameraVariable))
class URotator3fCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FRotator3f;

	static const ECameraVariableType VariableType = ECameraVariableType::Rotator3f;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FRotator3f& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Rotator3f; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FRotator3f DefaultValue;
};

/** Rotator3d camera variable. */
UCLASS(MinimalAPI)
class URotator3dCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FRotator3d;

	static const ECameraVariableType VariableType = ECameraVariableType::Rotator3d;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FRotator3d& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Rotator3d; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FRotator3d DefaultValue;
};

/** Transform3f camera variable. */
UCLASS(MinimalAPI, meta=(DeprecatedCameraVariable))
class UTransform3fCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FTransform3f;

	static const ECameraVariableType VariableType = ECameraVariableType::Transform3f;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FTransform3f& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Transform3f; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FTransform3f DefaultValue;
};

/** Transform3d camera variable. */
UCLASS(MinimalAPI)
class UTransform3dCameraVariable : public UCameraVariableAsset
{
	GENERATED_BODY()

public:

	using ValueType = FTransform3d;

	static const ECameraVariableType VariableType = ECameraVariableType::Transform3d;

	const ValueType& GetDefaultValue() const { return DefaultValue; }
	void SetDefaultValue(const FTransform3d& InValue) { DefaultValue = InValue; }

	virtual ECameraVariableType GetVariableType() const override { return ECameraVariableType::Transform3d; }
	virtual const uint8* GetDefaultValuePtr() const override { return reinterpret_cast<const uint8*>(&DefaultValue); }

#if WITH_EDITOR
	virtual FString FormatDefaultValue() const override { return DefaultValue.ToString(); }
#endif  // WITH_EDITOR

public:

	/** The default value of this variable. */
	UPROPERTY(EditAnywhere, Category=Camera)
	FTransform3d DefaultValue;
};

/**
 * Getter object for adding a camera variable reference to a camera node graph.
 */
UCLASS(MinimalAPI, meta=(ObjectTreeGraphSelfPinDirection="Output"))
class UCameraVariableAssetGetter
	: public UObject
	, public IObjectTreeGraphObject
{
	GENERATED_BODY()

public:

	/** The variable asset to get. */
	UPROPERTY()
	TObjectPtr<UCameraVariableAsset> Variable;

	/** The location of this node in the graph. */
	UPROPERTY()
	FIntVector2 GraphNodePos = FIntVector2::ZeroValue;

#if WITH_EDITORONLY_DATA
	UE_API FString GetVariableDisplayName() const;
#endif  // WITH_EDITORONLY_DATA

#if WITH_EDITOR
	UE_API FText GetVariableAssetDisplayText() const;
#endif  // WITH_EDITOR
	
protected:

	// IObjectTreeGraphObject interface.
#if WITH_EDITOR
	virtual void GetGraphNodePosition(FName InGraphName, int32& NodePosX, int32& NodePosY) const override;
	virtual void OnGraphNodeMoved(FName InGraphName, int32 NodePosX, int32 NodePosY, bool bMarkDirty) override;
#endif  // WITH_EDITOR
};

#undef UE_API

