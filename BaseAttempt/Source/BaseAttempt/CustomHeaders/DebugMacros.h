#pragma once
#include "DrawDebugHelpers.h"


#define DRAW_SPHERE(Location) if(GetWorld()) { DrawDebugSphere(GetWorld(), Location, 25.f, 30, FColor::Red, true, 30.f); }
#define DRAW_SPHERE_FRAME(Location,Color) if(GetWorld()) { DrawDebugSphere(GetWorld(), Location, 25.f, 30, FColor::Color, false, -1.f); }
#define DRAW_SPHERE_COLOR(Location,Color) if(GetWorld()) { DrawDebugSphere(GetWorld(), Location, 25.f, 30, FColor::Color, true, 30.f); }
#define DRAW_LINE(Start, End) if(GetWorld()) { DrawDebugLine(GetWorld(), Start, End, FColor::Green, true, -1.f, 0, 1.f); }
#define DRAW_LINE_FRAME(Start, End) if(GetWorld()) { DrawDebugLine(GetWorld(), Start, End, FColor::Green, false, -1.f, 0, -1.f); }
#define DRAW_POINT(Location) if(GetWorld()) { DrawDebugPoint(GetWorld(), Location, 10.f, FColor::Blue, true, 30.f); }
#define DRAW_VECTOR(Start, End) if(GetWorld()) { DrawDebugLine(GetWorld(), Start, End, FColor::Yellow, true, -1.f, 0, 1.f) ;DrawDebugPoint(GetWorld(), End, 10.f, FColor::Blue, true, 30.f); }
#define DRAW_VECTOR_FRAME(Start, End) if(GetWorld()) { DrawDebugLine(GetWorld(), Start, End, FColor::Yellow, false, -1.f, 0, -1.f) ;DrawDebugPoint(GetWorld(), End, 10.f, FColor::Blue, false, -1.f); }
