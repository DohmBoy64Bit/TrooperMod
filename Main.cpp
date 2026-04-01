#include <Windows.h>
#include <iostream>

// Include the main SDK header. The actual cpp files are compiled separately via CMake.
#include "../SDK/CppSDK/SDK.hpp"

DWORD WINAPI MainThread(HMODULE hModule)
{
    // 1. Allocate a console for debugging
    AllocConsole();
    FILE* dummy;
    freopen_s(&dummy, "CONOUT$", "w", stdout);
    freopen_s(&dummy, "CONIN$", "r", stdin);

    std::cout << "[+] Starship Troopers Mod DLL Injected!" << std::endl;

    // 2. Initialize the SDK
    // In SDK.hpp, there's usually a global initialize call if required, or it just works out of the box because
    // Dumper-7 automatically offsets GObjects and FNames in Basic.hpp.

    std::cout << "[+] Waiting for Engine..." << std::endl;

    // Wait until the game has fully loaded the Engine
    SDK::UEngine* Engine = nullptr;
    while (!Engine)
    {
        Engine = SDK::UEngine::GetEngine();
        Sleep(100);
    }
    
    std::cout << "[+] Engine found at: " << Engine << std::endl;

    // 3. Main Mod Loop
    while (true)
    {
        // Press NUMPAD 0 to safely eject the DLL
        if (GetAsyncKeyState(VK_NUMPAD0) & 1)
        {
            break;
        }

        // Press F5 to iterate through the current level's actors and find bugs/players
        if (GetAsyncKeyState(VK_F5) & 1)
        {
            SDK::UWorld* World = SDK::UWorld::GetWorld();
            if (!World || !World->OwningGameInstance || !World->PersistentLevel)
                continue;

            SDK::APlayerController* MyController = World->OwningGameInstance->LocalPlayers[0]->PlayerController;
            if (MyController)
            {
                SDK::APawn* MyPawn = MyController->Pawn;
                if (MyPawn)
                {
                    std::cout << "Local Player Pawn: " << MyPawn->GetName() << std::endl;
                    
                    // You can check if the player is a specific subclass (e.g. MI Trooper or Mech)
                    // if (MyPawn->IsA(SDK::ABP_PlayerCharacterMI_C::StaticClass())) { ... }
                }
            }

            std::cout << "--- Scanning Actors ---" << std::endl;
            SDK::TArray<SDK::AActor*>& Actors = World->PersistentLevel->Actors;
            for (SDK::AActor* Actor : Actors)
            {
                if (!Actor || Actor->IsDefaultObject())
                    continue;

                // Example: Check if it's a Bug by name (or you could #include specific BP classes and use IsA)
                if (Actor->IsA(SDK::APawn::StaticClass()) && Actor->GetName().find("Bug") != std::string::npos)
                {
                    SDK::FVector Location = Actor->K2_GetActorLocation();
                    std::cout << "Found Bug: " << Actor->GetName() 
                              << " at (" << Location.X << ", " << Location.Y << ", " << Location.Z << ")" << std::endl;
                }
            }
            std::cout << "-----------------------" << std::endl;
        }

        Sleep(10); // Prevent high CPU usage
    }

    // 4. Cleanup and Eject
    std::cout << "[+] Ejecting..." << std::endl;
    FreeConsole();
    fclose(dummy);
    FreeLibraryAndExitThread(hModule, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpReserved)
{
    switch (reason)
    {
    case DLL_PROCESS_ATTACH:
        DisableThreadLibraryCalls(hModule);
        CreateThread(nullptr, 0, (LPTHREAD_START_ROUTINE)MainThread, hModule, 0, nullptr);
        break;
    }
    return TRUE;
}
