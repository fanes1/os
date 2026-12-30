// Deadlock2Threads.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <windows.h>
#include <conio.h>//_getch();



unsigned nThreads = 2;

HANDLE hThreads[2] = { 0 };
DWORD tidThreads[2] = { 0 };
int   Shared[2] = { 1,1 };

bool bTerminate = false;
CRITICAL_SECTION cs0, cs1;

DWORD WINAPI ThreadFunc0(LPVOID p);
DWORD WINAPI ThreadFunc1(LPVOID p);


LPTHREAD_START_ROUTINE twoThreads[] = { ThreadFunc0, ThreadFunc1 };



int main()
{
	printf("Hello World!\n");
	int iBreak = 0;
	const int ENTER = 13;
	while (true) {
		printf("Press ENTER to exit or any key to continue:\n");
		iBreak = _getch();
		if (iBreak == ENTER) break;

		printf("Making intentionally deadlock! \n");

		nThreads = 2;

		InitializeCriticalSection(&cs0);
		InitializeCriticalSection(&cs1);

		bTerminate = false;
		for (unsigned i = 0; i < nThreads; i++) {//CreateThread
			Shared[i] = 1;

			hThreads[i] = CreateThread(NULL, // pointer to security attributes
				0, // initial thread stack size
				twoThreads[i], // pointer to thread function
				(void*)i, // argument for new thread
				CREATE_SUSPENDED, // creation flags //0- not suspended
				&tidThreads[i]// pointer to receive thread ID	
			);



			if (!hThreads[i]) { perror("Invalid a thread's handle.\n"); return 1; }
		};//for

		//Start, that is   Do ResumeThread(s)
		for (unsigned int i = 0; i < nThreads; i++) ResumeThread(hThreads[i]);

		Sleep(5000);	bTerminate = true;

		DWORD dwRes = WaitForMultipleObjects(nThreads, hThreads, TRUE, 20000);

		if (dwRes == WAIT_FAILED) { perror("dwRes==WAIT_FAILED.\n"); return 1; };

		if (dwRes == WAIT_TIMEOUT)
		{
			perror("dwRes==WAIT_TIMEOUT: DEADLOCK\n ");
			TerminateThread(hThreads[0], 9);
			TerminateThread(hThreads[1], 9);
		}
		else
			printf("Threads were completed with dwRes == %d!\n", dwRes);

		DWORD dwExitCodeThread = 0;
		for (unsigned int i = 0; i < nThreads; i++) {
			GetExitCodeThread(hThreads[i], &dwExitCodeThread);
			printf("Shared[%d]=%d dwExitCodeThread[%d]=%d \n", i, Shared[i], i, dwExitCodeThread);
			CloseHandle(hThreads[i]);
		};

		DeleteCriticalSection(&cs0);
		DeleteCriticalSection(&cs1);
	}//while	
	return 0;
}//main


DWORD WINAPI ThreadFunc0(LPVOID p) {
	unsigned int x = 0;

	while (!bTerminate) {
		EnterCriticalSection(&cs1);
		x = Shared[1];
		Sleep(2000);
		EnterCriticalSection(&cs0);	//
		Shared[1] = x + Shared[0];
		LeaveCriticalSection(&cs1);//
		LeaveCriticalSection(&cs0);
	}
	return 0;
}//ThreadFunc


DWORD WINAPI ThreadFunc1(LPVOID p)
{
	unsigned int x = 0;

	while (!bTerminate) {
		EnterCriticalSection(&cs0);

		x = Shared[0];
		Sleep(2000);
		EnterCriticalSection(&cs1);	//
		Shared[0] = x - Shared[1];

		LeaveCriticalSection(&cs0);
		LeaveCriticalSection(&cs1);
	}
	return 0;
}//ThreadFunc