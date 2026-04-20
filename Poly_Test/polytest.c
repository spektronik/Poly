#include <stdio.h>
#include <malloc.h>
#include "poly_t.h"
#pragma warning(disable: 4996)
int main() {
	printf("Input first poly: ");
	char* poly_str = PolyRead();
	poly_t poly = PolyParse(poly_str);
	char* new_poly = PolyFormat(poly);
	printf("Input second poly: ");
	char* poly1 = PolyRead();
	poly_t poly2 = PolyParse(poly1);
	char* poly3 = PolyFormat(poly2);
	poly_t addpoly = PolyAdd(poly, poly2);
	poly_t subpoly = PolySub(poly, poly2);
	char* resaddpoly = PolyFormat(addpoly);
	char* ressubpoly = PolyFormat(subpoly);
	poly_t mulpoly = PolyMul(poly, poly2);
	char* resmulpoly = PolyFormat(mulpoly);


	printf("\n");

	printf("Frist poly: ");
	PolyWrite(new_poly);
	printf("Second poly: ");
	PolyWrite(poly3);
	printf("Result of Mul: ");
	PolyWrite(resmulpoly);
	printf("Result of Add: ");
	PolyWrite(resaddpoly);
	printf("Result of Sub: ");
	PolyWrite(ressubpoly);
	
}