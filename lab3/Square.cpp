// Square.cpp : первый узел конвейера, возводит числа в степень n (argv[1]).
//

#include "stdafx.h"
#include <iostream>
#include <cstdlib>


using namespace std;


int _tmain(int argc, _TCHAR* argv[])
{
	// степень берём из аргумента командной строки, а не из cin
	if (argc < 2) {
		cerr << "Usage: Square.exe n < input.txt" << endl;
		return 1;
	}
	int n = _ttoi(argv[1]);
	if (n < 2 || n > 5) {
		cerr << "n not in diapazone" << endl;
		return 1;
	}

	float x, y;
	int i = 0;
	char sTail[100] = { 0 };

	while (!cin.eof())
	{
		i++;
		sTail[0] = 0;
		cin >> x;
		if (cin.fail())
		{
			if (cin.eof())
				break;
			cin.clear();//all error flags are cleared.

			cin.getline(sTail, 100, '\n'); //What is in the error-line i?
			cerr << i << ':' << "Error" << ':' << sTail << endl;
			continue;
		}

		cin.getline(sTail, 100, '\n');//'\n' - delimiter after a number
		if (sTail[0] != 0)//Is it the empty string after a number?
		{
			cerr << i << ':' << "Error" << ':' << sTail << endl;
			continue;
		}

		y = 1.0f;
		for (int k = 0; k < n; ++k)
			y *= x;

		cout << y << endl;
	}

	return 0;
}