#include <iostream>
#include <Windows.h>
#include <conio.h>

int main()
{
	setlocale(LC_ALL, "Russian");

	HANDLE hSemaphore;
	hSemaphore = CreateSemaphore(NULL, 2, 2, L"Local/Semaphore");
	if (hSemaphore == NULL)
	{
		std::cout << "Ошибка создания семафора\n";
		return GetLastError();
	}		

	DWORD waitResult = WaitForSingleObject(hSemaphore, 0);

	if (waitResult == WAIT_TIMEOUT)
	{
		std::cout << "Превышено допустимое количество копий\n";	
		_getch();
		CloseHandle(hSemaphore);
		return 0;
	}

	std::cout << "Нажмите любую клавишу\n";
	_getch();

	ReleaseSemaphore(hSemaphore, 0, 0);
	CloseHandle(hSemaphore);

	return 0;
}