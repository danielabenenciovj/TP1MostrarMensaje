// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once // evita que este archivo se incluya más de una vez en la compilacionn, protege contra inclusiones multiples.

#include "CoreMinimal.h"// Incluye el core de las definiciones y utilidades esenciales de Unreal
#include "GameFramework/Character.h"// Incluye la clase base ACharacter, de la cual heredamos para tener movimiento, salto, etc.
class UInputAction;
#include "Logging/LogMacros.h"// Incluye macros para definir categorias de logs y poder mostrar mensajes en la consola.
#include "MyProject5Character.generated.h"// Macro obligatoria en las clases que usan UCLASS. 
// Genera codigo adicional que permite a Unreal Engine reflejar y trabajar con esta clase (editor, Blueprints, etc.).


// Forward declaration de clases que usamos como punteros, mejora los tiempos de compilacion.
class USpringArmComponent; // Brazo que mantiene la camara a cierta distancia del personaje.
class UCameraComponent;// Camara que sigue al jugador.
class UInputAction;          // Representa una acción de entrada (ej: saltar, mover).
struct FInputActionValue;// Contenedor que guarda los valores de una acción de entrada (ej: eje de movimiento).

DECLARE_LOG_CATEGORY_EXTERN(LogTemplateCharacter, Log, All);
// Declara una categoría de log personalizada para este personaje. 
// Se puede usar con UE_LOG(LogTemplateCharacter, Log, TEXT("mensaje")).
/**
 *  A simple player-controllable third person character
 *  Implements a controllable orbiting camera
 */
UCLASS(abstract)// Macro que declara esta clase como reconocida por el sistema de reflexion de Unreal. 
// "abstract" indica que no se puede instanciar directamente (puede requerir Blueprint o derivada).
class AMyProject5Character : public ACharacter// La clase principal del personaje. Hereda de ACharacter (ya tiene movimiento, física, etc.).
{
	GENERATED_BODY()// Macro que inserta codigo generado automaticamente (constructores, RTTI, etc.).

	/** Camera boom positioning the camera behind the character */
	// Componente que mantiene la camara detras del personaje 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* CameraBoom;

	/** Follow camera */
	// Camara que sigue al personaje 
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Components", meta = (AllowPrivateAccess = "true"))
	UCameraComponent* FollowCamera;
	
protected:

	/** Jump Input Action */
	// Accion de entrada que define el salto. Se puede modificar en el editor
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	// Accion de entrada que define el movimiento en el plano 
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	// Accion de entrada que define el movimiento de cámara con un stick o joystick
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* LookAction;

	/** Mouse Look Input Action */
	// Accion de entrada que define el movimiento de cámara con el mouse.
	UPROPERTY(EditAnywhere, Category="Input")
	UInputAction* MouseLookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* ShowMessageAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* AddLifeAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* RemoveLifeAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

public:

	/** Constructor */
	// Se llama al crear la clase. Se suele usar para inicializar componentes y valores por defecto.
	AMyProject5Character();	

	UPROPERTY(BlueprintReadWrite,EditAnywhere, Category="Stats")
	int Life = 100;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
	int Danio = 10;

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Stats")
	int Cura = 5;

protected:

	/** Initialize input action bindings */
	// Se sobrescribe este método para asociar acciones (JumpAction, MoveAction, etc.) con funciones.
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

protected:

	/** Called for movement input */
	// Funcion que recibe valores de la acción Move y mueve al personaje.
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	// Funcion que recibe valores de la acción Look y rota la cámara.
	void Look(const FInputActionValue& Value);

	

	

public:

	/** Handles move inputs from either controls or UI interfaces */
	// Función que se puede llamar desde Blueprints para mover al personaje directamente.
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	// Funcion que se puede llamar desde Blueprints para rotar la cámara directamente.
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	// Funcion que inicia el salto
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	// Funcion que detiene el salto 
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoJumpEnd();

	UFUNCTION(BlueprintCallable, category= "Input")
	virtual void ShowMessage();

	UFUNCTION(BlueprintCallable, category="Input")
	virtual void AddLife();

	UFUNCTION(BlueprintCallable, category = "Input")
	virtual void RemoveLife();


public:

	/** Returns CameraBoom subobject **/
	// Funcion  que devuelve el puntero al CameraBoom.
	FORCEINLINE class USpringArmComponent* GetCameraBoom() const { return CameraBoom; }

	/** Returns FollowCamera subobject **/
	// Función inline que devuelve el puntero a la cámara principal.
	FORCEINLINE class UCameraComponent* GetFollowCamera() const { return FollowCamera; }
};

