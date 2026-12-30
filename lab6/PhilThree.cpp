// PhilThree.cpp : три обедающих философа.
// ¬илка = критическа€ секци€. “упика нет: каждый берЄт сначала вилку с ћ≈Ќ№Ў»ћ номером.

#include <windows.h>
#include <stdio.h>

const int N = 3;       // философы и вилки
const int MEALS = 5;   // сколько раз ест каждый

enum State { THINKING, HUNGRY, EATING };

CRITICAL_SECTION forks[N];
CRITICAL_SECTION csPrint;    // защищает state[] и вывод
State state[N];              // только дл€ протокола, потоками не управл€ет

// сменить состо€ние и вывести строку протокола
void setState(int i, State st)
{
	const char* names[] = { "THINKING", "HUNGRY", "EATING" };

	EnterCriticalSection(&csPrint);
	state[i] = st;
	printf("ph(%d): ", i);
	for (int k = 0; k < N; k++)
		printf("st(%d)=%-8s ", k, names[state[k]]);
	printf("\n");
	LeaveCriticalSection(&csPrint);
}

DWORD WINAPI philosopher(LPVOID p)
{
	int i = (int)(INT_PTR)p;
	int left = i;
	int right = (i + 1) % N;
	int first = left < right ? left : right;
	int second = left < right ? right : left;

	for (int m = 0; m < MEALS; m++)
	{
		Sleep(100);                              // думает

		setState(i, HUNGRY);
		EnterCriticalSection(&forks[first]);
		EnterCriticalSection(&forks[second]);

		setState(i, EATING);
		Sleep(100);                              // ест
		setState(i, THINKING);

		LeaveCriticalSection(&forks[second]);
		LeaveCriticalSection(&forks[first]);
	}
	return 0;
}

int main()
{
	InitializeCriticalSection(&csPrint);
	for (int k = 0; k < N; k++)
		InitializeCriticalSection(&forks[k]);

	HANDLE threads[N];
	for (int k = 0; k < N; k++)
	{
		threads[k] = CreateThread(NULL, 0, philosopher, (LPVOID)(INT_PTR)k, 0, NULL);
		if (!threads[k])
		{
			printf("CreateThread failed: %lu\n", GetLastError());
			return 1;
		}
	}

	WaitForMultipleObjects(N, threads, TRUE, INFINITE);

	for (int k = 0; k < N; k++)
	{
		CloseHandle(threads[k]);
		DeleteCriticalSection(&forks[k]);
	}
	DeleteCriticalSection(&csPrint);

	printf("\nAll %d philosophers ate %d times. No deadlock.\n", N, MEALS);
	getchar();
	return 0;
}