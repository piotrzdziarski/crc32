// October 15, 2025; Piotr Zdziarski 
#ifndef Obl_crc32__
#define Obl_crc32__
#include "crc.h"
int Nf = 20325;
unsigned int Obl_crc32(const char* NazPliku = "Baza_Danych0.csv") {
	Crc32* sk = new Crc32();
	FILE* f = fopen(NazPliku, "rt");
	unsigned char *Z = new unsigned char[Nf + 4];
	for (int i = 0; i < Nf; i++) Z[i] = fgetc(f);
	sk->Reset();
	for (int i = 0; i < Nf; i++) sk->Add(Z[i]);
	unsigned int Wsk = sk->Get();
	printf("0x%08X\n", Wsk);
	fclose(f);
	return Wsk;
}
void Cmp_crc32(const char* NazPlik1 = "Baza_Danych0.csv", const char* NazPlik2 = "Baza_Danych0B.csv") {
	Crc32* sk1 = new Crc32();
	Crc32* sk2 = new Crc32();
	FILE* f1 = fopen(NazPlik1, "rt");
	FILE* f2 = fopen(NazPlik2, "rt");
	unsigned char* Z1 = new unsigned char[Nf];
	unsigned char* Z2 = new unsigned char[Nf];
	unsigned int* CrcB_History = new unsigned int[Nf];
	for (int i = 0; i < Nf; i++) { 
		Z1[i] = fgetc(f1);
		Z2[i] = fgetc(f2);
	}
	fclose(f1); fclose(f2);
	sk1->Reset(); sk2->Reset();
	int b, filesDiffer = 0;
	for (b = 0; b < Nf; b++) { 
		sk1->Add(Z1[b]);
		sk2->Add(Z2[b]);
		CrcB_History[b] = sk2->Get();
		if (!filesDiffer && (sk1->Get() != sk2->Get())) {
			filesDiffer = 1;
			printf("The files differ since a byte number: %d\n", b);
			printf("First file character: %c\n", Z1[b]);
			printf("Second file character: %c\n", Z2[b]);
		}
	}
	if (!filesDiffer) {
		printf("The files are identical\n");
		delete sk1; delete sk2; delete[]Z1; delete[]Z2;
		return;
	}
	sk2->SetValidCrc(sk1->Get());
	unsigned int smallestDifference = UINT_MAX * 2, dif, smallestDifferenceByteNumber;
	for (int i = Nf - 1; i >= 0; i--) {
		dif = sk2->Get() - CrcB_History[i];
		if (dif < 0) dif = -dif; 
		if (dif < smallestDifference) {
			smallestDifference = dif;
			smallestDifferenceByteNumber = i;
		}
		sk2->Reverse(Z2[i]);
	}
	printf("Possible differing byte number: %d\n", smallestDifferenceByteNumber + 4);
	char c = Z2[smallestDifferenceByteNumber + 4];
	printf("Possible smallest difference (integer): %d\n", smallestDifference);
	printf("Possible wrong byte: %c; Possible correct byte: %c\n", c, c ^ smallestDifference);
	delete sk1; delete sk2; delete[]Z1; delete[]Z2;
}
#endif
