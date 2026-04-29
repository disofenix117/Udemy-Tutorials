#pragma once

#include "DrawDebugHelpers.h"

//MACROS  (Cambia la linea de codigo purpura por lo que esta definido

#define PI 3.14159265359


#define Draw_SphereGrid(Location) if (GetWorld())	DrawDebugSphere(GetWorld(), Location, 25.f, 24, FColor::Red,true);
#define DrawLineForward(End) if (GetWorld())	DrawDebugLine(GetWorld(), GetActorLocation(),GetActorLocation()+ GetActorForwardVector()* End, FColor::White, true, -1, 0, 1);
#define DrawVector(StartLoc,EndLoc) if(GetWorld()) \
{\
	DrawDebugLine(GetWorld(),StartLoc,EndLoc, FColor::White, true, -1, 0, 1);\
	DrawDebugPoint(GetWorld(), EndLoc,15,FColor::Emerald,true);\
}	