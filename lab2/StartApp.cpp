// StartApp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Windows.h"
#include <locale.h>

int main(int argc, char* argv[])
//int main()
{
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, ".1251");

    std::cout << "Hello World!\n";


#define BUFSIZE 4096

    DWORD dwRet;
    LPTSTR pszValue;
    pszValue = new TCHAR[BUFSIZE];
    //0) Check var "mydir"
    dwRet = GetEnvironmentVariable(TEXT("mydir"), pszValue, BUFSIZE); //set mydir
    if (0 == dwRet)
    {
        printf("Environment variable does not exist.\n");
    }
    else
    {
        wprintf(L"\nValue of var mydir :\n%s", pszValue);
        //Delete var mydir
        SetEnvironmentVariable(TEXT("mydir"), NULL); //set mydir=
    }

    //1) Get Old value of var path in pszPathValue
    //1
    LPTSTR pszPathValue = new TCHAR[BUFSIZE];
    dwRet = GetEnvironmentVariable(TEXT("PATH"), pszPathValue, BUFSIZE);
    wprintf(L"\nValue of var path :\n%s", pszPathValue);

    //2)Change var path
    LPTSTR pszNewPathValue = new TCHAR[2 * BUFSIZE];
    swprintf(pszNewPathValue, 2000, L"%s;%s",
        L"C:\\Users\\User", pszPathValue);

    //wprintf(L"\nNew Value of var path :\n%s", pszNewPathValue);
    //getchar();

    //3)Set new value path
    SetEnvironmentVariable(L"path", pszNewPathValue);
    LPTSTR pszChangedPathValue = new TCHAR[2 * BUFSIZE];
    dwRet = GetEnvironmentVariable(TEXT("path"), pszChangedPathValue, 2 * BUFSIZE);
    wprintf(L"\nChanged Value of var path :\n%s", pszChangedPathValue);
    getchar();

    //=================================================================
    // Create a child process. 
  //BOOL b = SetDllDirectoryA("D:\\OS263\\SomeDLL");
    //  [in, optional] LPCSTR lpPathName
    //);

    DWORD dwFlags = CREATE_NEW_CONSOLE | BELOW_NORMAL_PRIORITY_CLASS; //for no /B and for /BELOWNORMAL

    STARTUPINFO si = { sizeof(STARTUPINFO) };
    PROCESS_INFORMATION pi;

    TCHAR szCommandLine[] = TEXT("C:\\OS264\\slnStartApp\\Debug\\Main.exe C:\\Users\\User");


    LPTSTR pszCurrentDirectory = new TCHAR[BUFSIZE]{ TEXT("C:\\OS264\\slnStartApp\\Main") };

    //swprintf(pszCurrentDirectory, L"%s\\%s", value_mydirSolution, value_mydirImplicitClientDLL);

    CopyFile(TEXT("C:\\OS264\\slnStartApp\\Debug\\A.dll"), TEXT("C:\\Users\\User\\A.dll"), false);
    DeleteFile(TEXT("C:\\OS264\\slnStartApp\\Debug\\A.dll"));

    BOOL  fSuccess;

    fSuccess = CreateProcess(
        NULL,
        szCommandLine,
        NULL, //SECURITY_ATTRIBUTES for Child Process
        NULL, //SECURITY_ATTRIBUTES for Primary Thread of Child Process
        TRUE,  //inherit parent's kernel objects 
        dwFlags,
        NULL,     // inherit parent's environment, that is "StartApp.exe" 
        pszCurrentDirectory,
        &si,
        &pi);


    if (!fSuccess)
    {
        printf("CreateProcess failed (%d)\n", GetLastError());
    }
    else
        WaitForSingleObject(pi.hProcess, INFINITE); //pi.hProcess is the HANDLE of Child Process//for /WAIT



    printf("Finishing StartApp...\n");
    getchar();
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
