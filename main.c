#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
	if (argc != 4) {
		fprintf(stderr, "Usage: encode/decode [INPUT_FILE] [OUTPUT_FILE]\n");
		return 1;
	}

	int to_encode;
	if (strcmp(argv[1], "encode") == 0) {
		to_encode = 1;
	} else if (strcmp(argv[1], "decode") == 0) {
		to_encode = 0;
	} else {
		fprintf(stderr, "Wrong command\n");
		return 1;
	}

	FILE *input;
	FILE *output;	

	if (!(input = fopen(argv[2], "rb"))) {
		perror("fopen input");
		return 1;
	}

	if (!(output = fopen(argv[3], "wb"))) {
		perror("fopen output");
		return 1;
	}	

	if (to_encode) {
		int cur_char = 0;
		int prev_char = fgetc(input);
		int cnt = 0;

		while ((cur_char = fgetc(input)) != EOF) {
			if (prev_char == cur_char && cnt < 255) {
				cnt++;
			} else {
				fputc(prev_char, output);
				fputc(cnt, output);
				cnt = 0;
			}

			prev_char = cur_char;
		}

		fputc(prev_char, output);
		fputc(cnt, output);
	} else {
		int cur_char, cnt;
		while ((cur_char = fgetc(input)) != EOF) {
			cnt = fgetc(input);

			for (int i = 0; i < cnt + 1; i++) {	
				fputc(cur_char, output);
			}
		}
	}

	fclose(input);
	fclose(output);

	return 0;
}
