// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesLAB01USFXGameMode.h"
#include "NavesLAB01USFXPawn.h"
#include "Enemigo.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"

ANavesLAB01USFXGameMode::ANavesLAB01USFXGameMode()
{
    DefaultPawnClass = ANavesLAB01USFXPawn::StaticClass();
}

void ANavesLAB01USFXGameMode::BeginPlay()
{
    Super::BeginPlay();

    UWorld* World = GetWorld();
    if (!World) return;

    // Spawn 20 naves y agregar a array
    for (int32 i = 0; i < 20; i++)
    {
        FVector UbicacionSpawn(-600 + (i * 50), 150 + FMath::Sin(i) * 50, 150);
        AEnemigo* NuevaNave = World->SpawnActor<AEnemigo>(AEnemigo::StaticClass(), UbicacionSpawn, FRotator::ZeroRotator);

        if (NuevaNave)
        {
            NuevaNave->bMovimientoAutonomo = true;
            AEnemigos.Add(NuevaNave);
        }
    }

    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);

    // Iniciar timer cada 5 seg
    GetWorldTimerManager().SetTimer(TimerFormacion, this, &ANavesLAB01USFXGameMode::FormarNavesFrentePawn, IntervaloFormacion, true);
}

void ANavesLAB01USFXGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ANavesLAB01USFXGameMode::FormarNavesFrentePawn()
{
    if (!PlayerPawn || AEnemigos.Num() == 0)
        return;

    // 1. Avanzamos al siguiente estado (0, 1, 2)
    EstadoFormacion++;
    if (EstadoFormacion > 2)
    {
        EstadoFormacion = 0; // Reiniciar el ciclo
    }

    if (EstadoFormacion == 1)
    {
        // ESTADO 1: CÍRCULO FRENTE A LA NAVE 
        FVector UbicacionPawn = PlayerPawn->GetActorLocation();
        FVector DireccionFrente = PlayerPawn->GetActorForwardVector();

        // El centro está a 800 unidades delante del jugador
        FVector CentroCirculo = UbicacionPawn + (DireccionFrente * 800.0f);
        float Radio = 500.0f;

        for (int32 i = 0; i < AEnemigos.Num(); i++)
        {
            if (AEnemigo* Nave = AEnemigos[i])
            {
                float AnguloGrados = (i * 360.0f) / AEnemigos.Num();
                float AnguloRadianes = FMath::DegreesToRadians(AnguloGrados);
                float X = CentroCirculo.X + (Radio * FMath::Cos(AnguloRadianes));
                float Y = CentroCirculo.Y + (Radio * FMath::Sin(AnguloRadianes));

                Nave->PosicionDestinoGameMode = FVector(X, Y, CentroCirculo.Z);
                Nave->bMovimientoAutonomo = false;
            }
        }
        UE_LOG(LogTemp, Warning, TEXT("Estado 1: Naves formando un círculo al FRENTE"));
    }
    else if (EstadoFormacion == 2)
    {
        // ESTADO 2: CÍRCULO RODEANDO AL JUGADOR 
        FVector UbicacionPawn = PlayerPawn->GetActorLocation();

        
        FVector CentroCirculo = UbicacionPawn;
        float Radio = 600.0f; /

        for (int32 i = 0; i < AEnemigos.Num(); i++)
        {
            if (AEnemigo* Nave = AEnemigos[i])
            {
                float AnguloGrados = (i * 360.0f) / AEnemigos.Num();
                float AnguloRadianes = FMath::DegreesToRadians(AnguloGrados);
                float X = CentroCirculo.X + (Radio * FMath::Cos(AnguloRadianes));
                float Y = CentroCirculo.Y + (Radio * FMath::Sin(AnguloRadianes));

                Nave->PosicionDestinoGameMode = FVector(X, Y, CentroCirculo.Z);
                Nave->bMovimientoAutonomo = false;
            }
        }
        UE_LOG(LogTemp, Warning, TEXT("Estado 2: Naves RODEANDO al jugador"));
    }
    else
    {
        // ESTADO 0: REGRESAR A MOVIMIENTO AUTÓNOMO
        for (int32 i = 0; i < AEnemigos.Num(); i++)
        {
            if (AEnemigo* Nave = AEnemigos[i])
            {
                Nave->bMovimientoAutonomo = true;
            }
        }
        UE_LOG(LogTemp, Warning, TEXT("Estado 0: Naves volviendo a su ruta autónoma"));
    }
}


