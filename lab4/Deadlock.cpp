// Deadlock.cpp : Defines the entry point for the console application.

#include "stdafx.h"
#include <conio.h>
#define _WIN32_WINNT 0x0400
#include <windows.h>
#include <process.h>

unsigned nThreads = 2;

HANDLE		   hThreads[2] = { 0 };
unsigned int tidThreads[2] = { 0 };
int              Shared[2] = { 1,1 };

bool bTerminate = false;
CRITICAL_SECTION cs0, cs1;

unsigned int _stdcall ThreadFunc0(void* p);
unsigned int _stdcall ThreadFunc1(void* p);

typedef unsigned int(_stdcall* PThreadFunc)(void*);

PThreadFunc twoThreads[] = { ThreadFunc0, ThreadFunc1 };


int main(int argc, char* argv[]) {
	printf("Hello World!\n");

	while (true) {
		printf("Press ENTER to exit or any key to continue:\n");
		if (_getch() == '\r') break;
		printf("No deadlock! \n");

		nThreads = 2;

		InitializeCriticalSection(&cs0);
		InitializeCriticalSection(&cs1);

		bTerminate = false;
		for (unsigned i = 0; i < nThreads; i++) {//CreateThread
			Shared[i] = 1;
			hThreads[i] = (void*)_beginthreadex(0,  // pointer to security attributes
				0,  // initial thread stack size
				twoThreads[i],  // pointer to thread function
				(void*)i,  // argument for new thread
				CREATE_SUSPENDED,  // creation flags //0
				&tidThreads[i]  // pointer to receive thread ID	
			);
			if (!hThreads[i]) { perror("Invalid a thread's handle.\n"); return 1; }
		};//for

		//Start, that is   Do ResumeThread(s)
		for (int i = 0; i < nThreads; i++) ResumeThread(hThreads[i]);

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
		for (int i = 0; i < nThreads; i++) {
			GetExitCodeThread(hThreads[i], &dwExitCodeThread);
			printf("Shared[%d]=%d dwExitCodeThread[%d]=%d \n", i, Shared[i], i, dwExitCodeThread);
			CloseHandle(hThreads[i]);
		};

		DeleteCriticalSection(&cs0);
		DeleteCriticalSection(&cs1);
	}//while	
	return 0;
}//main


unsigned int _stdcall ThreadFunc0(void* p) {
	unsigned int x = 0;
	while (!bTerminate) {
		EnterCriticalSection(&cs1);
		EnterCriticalSection(&cs0);	//
		x = Shared[1];
		Sleep(2000);
		Shared[1] = x + Shared[0];
		LeaveCriticalSection(&cs0);
		LeaveCriticalSection(&cs1);//
	}
	return 0;
}//ThreadFunc

unsigned int _stdcall ThreadFunc1(void* p) {
	unsigned int x = 0;
	while (!bTerminate) {
		EnterCriticalSection(&cs1);
		EnterCriticalSection(&cs0);

		x = Shared[0];
		Sleep(2000);
		Shared[0] = x - Shared[1];

		LeaveCriticalSection(&cs0);
		LeaveCriticalSection(&cs1);
	}
	return 0;
}//ThreadFunc