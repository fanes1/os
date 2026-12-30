// Main.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <process.h>
#include <wtypes.h> //For DWORD
#include "..\\A\\A.h"

#ifdef A_EXPORTS
#define MAIN_DEFINED 0
#else
#define MAIN_NOT_DEFINED 1
#endif
//New example of an imported variable from A.dll(see A.cpp)
extern "C" __declspec(dllimport) int nStudents;

int main(int argc,      // Number of strings in array argv
    char* argv[]   // Array of command-line argument strings
    )  
//int main()
{
    int count;

    // Display each command-line argument.
    std::cout << "\nCommand-line arguments:\n";
    for (count = 0; count < argc; count++)
        std::cout << "  argv[" << count << "]   "
        << argv[count] << "\n";
    

    //char allDll[MAX_PATH1] = "D:\\OS26\\SomeDLL";
    //BOOL SetDllDirectoryA(
    //	[in, optional] LPCSTR lpPathName
    //);
    //SetDllDirectoryA(allDll);
    //SetDllDirectoryA(NULL);

    printf("Press the key Enter to quit:\n");
    std::getchar();
    //return 0;
    //
    std::cout << "\n\nHello World!\n";
    DWORD pid=GetCurrentProcessId();
    printf("Main Process Id: %d\n",pid);
    //
    printf("nStudents:%d\n", nStudents);
    printf("A_EXPORTS is not defined in Main.cpp :%d\n", MAIN_NOT_DEFINED);
    //
    printf("nA:%d\n",nA);
    int r = fnA();
    printf("fnA()=%d\n", r);
    CA ca=CA();
    int x2 = ca.x2(7);
    printf("ca.x2(7)=%d\n", x2);

    printf("\nModules in Adress Space\n");
    Modules();
    
    printf("Press the key Enter to quit Main:\n");
    std::getchar();
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
