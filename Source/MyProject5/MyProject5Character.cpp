// Copyright Epic Games, Inc. All Rights Reserved.

#include "MyProject5Character.h" //incluye la declaracion la clase 
#include "Engine/LocalPlayer.h" //inlcuye la clase ULocalPlayer
#include "Camera/CameraComponent.h" // incluye la clase ucameracomponent
#include "Components/CapsuleComponent.h" // incluye Ucapsulecomponent	
#include "GameFramework/CharacterMovementComponent.h"//incluye charactermovementcomponent	
#include "GameFramework/SpringArmComponent.h"// incluye uspringArmcomponent
#include "GameFramework/Controller.h" // incluye Acontroller
#include "EnhancedInputComponent.h" // Incluye Enhancedinputcomponent 
#include "EnhancedInputSubsystems.h" //inlcuye enhancedimput subsystems
#include "InputActionValue.h" // incluye inputActionValue
#include "InputMappingContext.h" 
#include "MyProject5.h" // incluye el header del proyecto


// es el constructor que inicializa los valores y crea componentes.
AMyProject5Character::AMyProject5Character()
{
	// Set size for collision capsule
	// setea el tamaño del componente capsula para colisiones (radio=42, altura=96).
	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);
		
	// Don't rotate when the controller rotates. Let that just affect the camera.
	// Desactiva rotaciones automaticas según el controlador, solo rota la camara
	bUseControllerRotationPitch = false;// evita que el pitch (mirar arriba/abajo) rote al personaje
	bUseControllerRotationYaw = false;// evita que el yaw (izquierda/derecha) rote al personaje
	bUseControllerRotationRoll = false; //evita rotacion de roll(inclinación lateral)

	// Configure character movement
	GetCharacterMovement()->bOrientRotationToMovement = true;// hace que el personaje mire hacia donde se mueve
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 500.0f, 0.0f);// RotationRate controla qué tan rapido podes girar el personaje.

	// Note: For faster iteration times these variables, and many more, can be tweaked in the Character Blueprint
	// instead of recompiling to adjust them
	GetCharacterMovement()->JumpZVelocity = 500.f;// fuerza de salto. Si lo subis, salta mas alto.
	GetCharacterMovement()->AirControl = 0.35f;// control en el aire (0 = ninguno, 1 = total)
	GetCharacterMovement()->MaxWalkSpeed = 500.f; // velocidad de caminar. Subis este valor te moves mas rapido.
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f; // velocidad mínima al usar joystick 
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;// que tan rapido frena al soltar movimiento.
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;// desaceleración al caer.

	// Create a camera boom (pulls in towards the player if there is a collision). Evita que la cámara atraviese paredes.
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));// lo attachea al RootComponent del character.
	CameraBoom->SetupAttachment(RootComponent);// distancia entre cámara y personaje.
	CameraBoom->TargetArmLength = 400.0f;// Si se aumenta este valor, la camara se aleja.
	CameraBoom->bUsePawnControlRotation = true;// hace que el boom siga la rotación del controlador.

	// Create a follow camera
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName); // la agrega al final del boom.
	FollowCamera->bUsePawnControlRotation = false;// evita que la cámara rote con el personaje directamente.

	// Note: The skeletal mesh and anim blueprint references on the Mesh component (inherited from Character) 
	// are set in the derived blueprint asset named ThirdPersonCharacter (to avoid direct content references in C++)
}


// Configura el sistema de inputs para el personaje.
void AMyProject5Character::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	// castea el componente de input al tipo EnhancedInputComponent
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		
		// Jumping
		// Asocia la accion de salto. JumpAction se dispara cuando se presiona.
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
		// Se dispara cuando se suelta la tecla de salto.
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

		// Moving
		// Asocia accion de movimiento. Recibe un Vector2D de direcciones (X=der/izq, Y=adelante/atras).
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMyProject5Character::Move);
		// Asocia acciion de mirar con el mouse.
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &AMyProject5Character::Look);

		// Looking
		// Asocia acción de mirar con joystick (LookAction)
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMyProject5Character::Look);

		EnhancedInputComponent->BindAction(ShowMessageAction, ETriggerEvent::Started, this, &AMyProject5Character::ShowMessage);

		EnhancedInputComponent->BindAction(AddLifeAction, ETriggerEvent::Started, this, &AMyProject5Character::AddLife);

		EnhancedInputComponent->BindAction(RemoveLifeAction, ETriggerEvent::Started, this, &AMyProject5Character::RemoveLife);
	}
	else
	{
		// Si falla el casteo, tira error. Significa que no hay EnhancedInputComponent para el personaje.
		UE_LOG(LogMyProject5, Error, TEXT("'%s' Failed to find an Enhanced Input component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}

// Función para procesar movimiento.
// Recibe un InputActionValue que es un Vector2D (X=der/izq, Y=adelante/atrás).
void AMyProject5Character::Move(const FInputActionValue& Value)
{
	// input is a Vector2D
	// Convierte el valor a un FVector2D.
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	// Llama a DoMove pasando X (derecha/izquierda) y Y (adelante/atrás)
	DoMove(MovementVector.X, MovementVector.Y);
}

// Implementa el movimiento físico del personaje.
// Función para procesar mirada.
// Recibe un InputActionValue que es un Vector2D (X=yaw, Y=pitch).
void AMyProject5Character::Look(const FInputActionValue& Value)
{
	// input is a Vector2D
	// Convierte el valor a un FVector2D.
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	// Llama a DoLook pasando X (yaw) y Y (pitch).
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

// Implementa el movimiento físico del personaje.
void AMyProject5Character::DoMove(float Right, float Forward)
{
	// Verifica que exista un Controller (quien maneja al Pawn).
	if (GetController() != nullptr)
	{
		// find out which way is forward
		// Obtiene la rotación del controlador.
		const FRotator Rotation = GetController()->GetControlRotation();
		// Genera un rotator con solo el Yaw (rotación horizontal).
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		// Calcula vector de dirección hacia adelante basado en yaw.
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		// Calcula vector de dirección hacia la derecha basado en yaw
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		// Aplica movimiento en dirección adelante/atrás según Forward.
		AddMovementInput(ForwardDirection, Forward);

		// Aplica movimiento en dirección derecha/izquierda según Right.
		AddMovementInput(RightDirection, Right);
	}
}

// Implementa la rotación de cámara y personaje al mirar.
void AMyProject5Character::DoLook(float Yaw, float Pitch)
{
	// Verifica que exista un Controller.
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		// Añade rotación en yaw (izquierda/derecha).
		AddControllerYawInput(Yaw);
		// Añade rotación en pitch (arriba/abajo).
		AddControllerPitchInput(Pitch);
	}
}

// Función para iniciar el salto (puede usarse como binding alternativo).
void AMyProject5Character::DoJumpStart()
{
	// Le dice al Character que salte.
	Jump();
}
// Función para terminar el salto (puede usarse como binding alternativo).
void AMyProject5Character::DoJumpEnd()
{
	// signal the character to stop jumping
	// le dice al Character que deje de saltar.
	StopJumping();
}

void AMyProject5Character::ShowMessage()
{

	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, FString::Printf(TEXT("Tu vida es: ")) + FString::FromInt(Life));
	}

}

void AMyProject5Character::AddLife()
{
	Life = Life + Cura;
	if (GEngine) {
			GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, FString::Printf(TEXT("Te curaste: ")) + FString::FromInt(Cura));
		}
}

void AMyProject5Character::RemoveLife()
{

	Life = Life - Danio;
	if (GEngine) {
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Green, FString::Printf(TEXT("Te hicieron danio: ")) + FString::FromInt(Danio));
	}
}
