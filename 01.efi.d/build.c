#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include <unistd.h>
#include <errno.h>
#include <sys/wait.h>

static void panic(const char *reason)
{
	fprintf(stderr. "%s\n", reason);
	abort();
}

statuc void run(char **argv)
{
	pid_t pid = fork();
	if (pid == -1){
		panic("fork failed");
	if (pid == 0) {
		execvp(argv[0], argv);
		exit(1);
	}

	// parent

	int status;
	waitpid(pid, &status, 0);

	if (!WIFEXITED(status))

		panic("child process crashed");

	if(WEXITSTATUS(status) != 0)
		panic("child process failed");
}

int main(int argc, char **argv)
{
	{
		const char *child_argv[] = {
			"gcc",
			"-Ignu-efi-dir/inc",
			"-fpic",
			"ffreestanding",
			"-fno-stack-protector",
			"-fshort-wchar",
			"-mno-red-zone",
			"-maccumulate-outgoing-args",
			"-c", "main.c",
			"-o", "main.o",
		};
		print_and_run(child_argv);
	}
	{
		const char *child_argv[] = {
			"ld",
			"-shared",
			"-Bsymbolic",
			"Lgnu-efi-dir/x86_64/lib",
			"Lgnu-efi-dir/x86_64/gnuefi",
			"Tgnu-efi-dir/gnuefi/elf_x86_64_efi.lds",
			"gnu-efi-dir/x86_64/gnuefi/crt0-efi-x86_64.o",
			"main.o",
			"-o", "main.so",
			"lgnuefi",
			"-lefi",
		};
		print_and_run(child_argv);
	}
	{
		const char *child_argv[] = {
			"objcopy",
			"-j", ".text",
			"-j", ".sdata",
			"-j", ".data",
			"-j", ".rodata",
			"-j", ".dynamic",
			"-j", ".dynsym",
			"-j", ".rel",
			"-j", ".rela",
			"-j", ".rel.*",
			"-j", ".rela.*",
			"-j", ".relac",
			"--output-target", "efi-app-x86_64",
			"--subsystem=10",
			"main.so",
			"main.efi",
		};
		print_and_run(child_argv);
	}
}
