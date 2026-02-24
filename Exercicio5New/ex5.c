#include <windows.h>
#include <tchar.h>
#include <fcntl.h>
#include <io.h>
#include <stdio.h>

#define MAX_LENGTH 200

int _tmain(int argc, LPTSTR argv[]) {
#ifdef UNICODE
	_setmode(_fileno(stdin), _O_WTEXT);
	_setmode(_fileno(stdout), _O_WTEXT);
	_setmode(_fileno(stderr), _O_WTEXT);
#endif
	TCHAR filename[MAX_LENGTH];
	TCHAR appName[MAX_LENGTH];

	int nExecutions;

	if (argc == 1)
	{
		nExecutions = 0;
	}
	else
	{
		nExecutions = _tstoi(argv[1]);
	}

	GetModuleFileName(NULL, filename, MAX_LENGTH);
	_tprintf(TEXT("O nome do ficheiro é: %s\n"), filename);

	do {
		//_fgetts(appName, MAX_LENGTH, stdin);
		//appName[_tcslen(appName) - 1] = '\0';

		STARTUPINFO si;
		PROCESS_INFORMATION pi;

		ZeroMemory(&si, sizeof(si));
		si.cb = sizeof(si);
		ZeroMemory(&pi, sizeof(pi));

		/*if(CreateProcess(NULL, appName, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi) == 0) {
			_tprintf(TEXT("Erro ao criar o processo com nome %s: %d\n"), appName, GetLastError());
		}*/

		if (nExecutions < 3)
		{
			nExecutions++;
			_stprintf(appName, TEXT("%s %d"), filename, nExecutions);
			CreateProcess(NULL, appName, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
		}

		break;
	} while (_tcsicmp(TEXT("FIM"), appName));

	return 0;
}