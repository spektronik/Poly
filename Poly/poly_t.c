#include <stdio.h>
#include <malloc.h>
#include <math.h>

typedef struct {
	int* degrees;
	int* coefficients;
}poly_t;

poly_t PolyCreate(poly_t poly, int size) {
	poly_t new_poly;
	new_poly.coefficients = realloc(poly.coefficients, size);
	if (new_poly.coefficients == NULL) {
		free(poly.coefficients);
	}
	new_poly.degrees = realloc(poly.degrees, size);
	if (new_poly.degrees == NULL) {
		free(poly.degrees);
	}
	return new_poly;
}

poly_t PolyParse(char* str) {
	poly_t new_poly;
	new_poly.coefficients = malloc(sizeof(int));
	new_poly.degrees = malloc(sizeof(int));
	int cnt = 0;
	int poly_coeff = 0;
	int poly_degree = 0;
	int sign = 1;
	while (str[cnt] != '\0') {
		if (str[cnt] == '-') {
			sign = -1;
		}
		if (str[cnt] == 'x') {
			new_poly.coefficients[poly_coeff] = 0;
			if (cnt == 0 || str[cnt-1] == ' ') {
				new_poly.coefficients[poly_coeff] = 1;
			}
			int cnt_of_coefficient = cnt - 1;
			int pos = 1;
			while (str[cnt_of_coefficient] != ' ' && cnt_of_coefficient>=0) {
				int num = str[cnt_of_coefficient] - 48;
				new_poly.coefficients[poly_coeff] += num * pos;
				pos *= 10;
				cnt_of_coefficient -= 1;
			}
			new_poly.coefficients[poly_coeff] *= sign;
			poly_coeff += 1;
			sign = 1;
			if (str[cnt+1] != '^' || str[cnt+1]=='\0') {
				new_poly.degrees[poly_degree] = 1;
				poly_degree++;
			}
		}
		if (str[cnt] == '^') {
			while (str[cnt] != ' ' && str[cnt]!='\0') {
				cnt++;
			}
			new_poly.degrees[poly_degree] = 0;
			int cnt_of_degree = cnt - 1;
			int pos = 1;
			int real_degree=0;
			while (str[cnt_of_degree] != '^') {
				int num = str[cnt_of_degree] - 48;
				new_poly.degrees[poly_degree] += num * pos;
				pos *= 10;
				cnt_of_degree-= 1;
			}
			poly_degree += 1;
			new_poly = PolyCreate(new_poly, sizeof(int) * (poly_coeff + 2));
		}
		if (((str[cnt] >= '0' && str[cnt] <= '9' && str[cnt + 1] == ' ') || (str[cnt] >= '0' && str[cnt] <= '9' && str[cnt + 1] == '\0'))) {
			int cnt_of_coefficient = cnt;
			new_poly.coefficients[poly_coeff] = 0;
			int pos = 1;
			while (str[cnt_of_coefficient] != ' ' && cnt_of_coefficient>=0) {
				int num = str[cnt_of_coefficient] - 48;
				new_poly.coefficients[poly_coeff] += num * pos;
				pos *= 10;
				cnt_of_coefficient -= 1;
			}
			new_poly.coefficients[poly_coeff] *= sign;
			poly_coeff += 1;
			sign = 1;
			new_poly.degrees[poly_degree] = 0;
			poly_degree++;
		}
		new_poly.degrees[poly_degree] = -1;
		int real_degree = new_poly.degrees[poly_degree - 1];
		int cnt2 = 0;
		while (new_poly.degrees[cnt2] != -1) {
			if (real_degree == new_poly.degrees[cnt2] && (poly_degree-1)!=cnt2) {
				new_poly.coefficients[cnt2] += new_poly.coefficients[poly_degree - 1];
				new_poly.degrees[poly_degree - 1] = -1;
				poly_degree--;
				poly_coeff--;
				break;
			}
			cnt2++;
		}
		cnt++;
	}
	new_poly.degrees[poly_degree] = -1;
	return new_poly;
}

char* Realloc_s(char* str, int size) {
	char* new_str = realloc(str, size);
	if (new_str == NULL) {
		free(str);
		return NULL;
	}
	return new_str;
}



char* PolyRead(void) {
	char symb;
	char* poly_str = malloc(sizeof(char));
	symb = getchar();
	int len = 0;
	while (symb!='\n' && symb != EOF) {
		poly_str[len] = symb;
		symb = getchar();
		len++;
		poly_str = Realloc_s(poly_str, (len + 1) * sizeof(char));
	}
	poly_str[len] = '\0';
	return poly_str;
}

void PolyWrite(char* poly_str) {
	int num = 0;
	while (poly_str[num] != '\0') {
		printf("%c", poly_str[num]);
		num++;
	}
	printf("\n");
}

void PolyDestroy(char* str) {
	free(str);
}

char* PolyFormat(poly_t poly) {
	char* str = malloc(sizeof(char)*100);
	if (str == NULL) {
		free(str);
		return NULL;
	}
	int cnt = 0;
	int poly_cnt = 0;
	while (poly.degrees[poly_cnt] != -1) {
		if (poly.coefficients[poly_cnt]) {
			int  flag1 = 0;
			int num = poly.coefficients[poly_cnt];
			str = Realloc_s(str, sizeof(char) * (cnt + 3 * (poly_cnt + 1)));
			if (poly_cnt == 0) {
				flag1 = 1;
			}
			if (num < 0) {
				str[cnt] = '-';
				cnt++;
			}
			if (num >= 0 && flag1 == 0) {
				str[cnt] = '+';
				cnt++;
			}
			if (num < 0 || poly_cnt>0) {
				str[cnt] = ' ';
				cnt++;
			}
			int del = 1;
			int cnt_of_del = 0;
			while (abs(num / del) > 9) {
				del *= 10;
				cnt_of_del++;
			}
			while (del != 0) {
				char symb = abs(num) / del + 48;
				if ((poly.degrees[poly_cnt] == 0 || cnt_of_del>0) || (abs(num)>1 && cnt_of_del==0)) {
					str[cnt] = symb;
					cnt++;
				}
				str = Realloc_s(str, sizeof(char) * (cnt + 3 * (poly_cnt + 1)));
				num %= del;
				del /= 10;
			}
			num = poly.degrees[poly_cnt];
			if (num > 0) {
				str[cnt] = 'x';
				cnt++;
				str = Realloc_s(str, sizeof(char) * (cnt + 3 * (poly_cnt + 1)));
			}
			if (num > 1) {
				str[cnt] = '^';
				cnt++;
				str = Realloc_s(str, sizeof(char) * (cnt + 3 * (poly_cnt + 1)));

				del = 1;
				while (abs(num / del) > 9) {
					del *= 10;
				}
				while (del != 0) {
					char symb = num / del + 48;
					str[cnt] = symb;
					str = Realloc_s(str, sizeof(char) * (cnt + 3 * (poly_cnt + 1)));
					cnt++;
					num %= del;
					del /= 10;
				}
			}
			str[cnt] = ' ';
			cnt++;
		}
		poly_cnt++;
	}
	str[cnt] = '\0';
	return str;
}

poly_t PolyAdd(poly_t poly1, poly_t poly2) {
	poly_t new_poly;
	new_poly.coefficients = malloc(sizeof(int));
	new_poly.degrees = malloc(sizeof(int));
	int cnt_of_poly1 = 0;
	while (poly1.degrees[cnt_of_poly1] != -1) {
		new_poly = PolyCreate(new_poly, sizeof(int) * (cnt_of_poly1 + 2));
		new_poly.coefficients[cnt_of_poly1] = poly1.coefficients[cnt_of_poly1];
		new_poly.degrees[cnt_of_poly1] = poly1.degrees[cnt_of_poly1];
		cnt_of_poly1++;
	}
	new_poly.degrees[cnt_of_poly1] = -1;
	int cnt_of_poly2 = 0;
	while (poly2.degrees[cnt_of_poly2] != -1) {
		int cnt = 0;
		int flag = 0;
		while (new_poly.degrees[cnt] != -1) {
			if (poly2.degrees[cnt_of_poly2] == new_poly.degrees[cnt]) {
				new_poly.coefficients[cnt] += poly2.coefficients[cnt_of_poly2];
				flag = 1;
			}
			cnt++;
		}
		if (flag == 0) {
			new_poly = PolyCreate(new_poly, sizeof(int) * (cnt_of_poly1 + cnt_of_poly2+3));
			new_poly.coefficients[cnt] = poly2.coefficients[cnt_of_poly2];
			new_poly.degrees[cnt] = poly2.degrees[cnt_of_poly2];
			new_poly.degrees[cnt + 1] = -1;
		}
		cnt_of_poly2++;
	}
	return new_poly;
}

poly_t PolySub(poly_t poly1, poly_t poly2) {
	poly_t new_poly;
	new_poly.coefficients = malloc(sizeof(int));
	new_poly.degrees = malloc(sizeof(int));
	int cnt_of_poly1 = 0;
	while (poly1.degrees[cnt_of_poly1] != -1) {
		new_poly = PolyCreate(new_poly, sizeof(int) * (cnt_of_poly1 + 2));
		new_poly.coefficients[cnt_of_poly1] = poly1.coefficients[cnt_of_poly1];
		new_poly.degrees[cnt_of_poly1] = poly1.degrees[cnt_of_poly1];
		cnt_of_poly1++;
	}
	new_poly.degrees[cnt_of_poly1] = -1;
	int cnt_of_poly2 = 0;
	while (poly2.degrees[cnt_of_poly2] != -1) {
		int cnt = 0;
		int flag = 0;
		while (new_poly.degrees[cnt] != -1) {
			if (poly2.degrees[cnt_of_poly2] == new_poly.degrees[cnt]) {
				new_poly.coefficients[cnt] -= poly2.coefficients[cnt_of_poly2];
				flag = 1;
			}
			cnt++;
		}
		if (flag == 0) {
			new_poly = PolyCreate(new_poly, sizeof(int) * (cnt_of_poly1 + cnt_of_poly2 + 3));
			new_poly.coefficients[cnt] =-poly2.coefficients[cnt_of_poly2];
			new_poly.degrees[cnt] = poly2.degrees[cnt_of_poly2];
			new_poly.degrees[cnt + 1] = -1;
		}
		cnt_of_poly2++;
	}
	return new_poly;
}

poly_t PolyMul(poly_t poly1, poly_t poly2) {
	poly_t new_poly;
	new_poly.coefficients = malloc(sizeof(int));
	new_poly.degrees = malloc(sizeof(int));
	int cnt = 0;
	int poly_cnt = 0;
	while (poly1.degrees[cnt] != -1) {
		int cnt2 = 0;
		while (poly2.degrees[cnt2] != -1) {
			new_poly.coefficients[poly_cnt] = poly1.coefficients[cnt] * poly2.coefficients[cnt2];
			new_poly.degrees[poly_cnt] = poly1.degrees[cnt] + poly2.degrees[cnt2];
			new_poly = PolyCreate(new_poly, sizeof(int)*(poly_cnt+2));
			cnt2++;
			poly_cnt++;
			new_poly.degrees[poly_cnt] = -1;
			int cnt3 = 0;
			while (new_poly.degrees[cnt3] != -1) {
				if (new_poly.degrees[poly_cnt - 1] == new_poly.degrees[cnt3] && cnt3 != (poly_cnt - 1)) {
					new_poly.coefficients[cnt3] += new_poly.coefficients[poly_cnt - 1];
					new_poly.degrees[poly_cnt - 1] = -1;
					poly_cnt--;
					break;
				}
				cnt3++;
			}
		}
		cnt++;
	}
	new_poly.degrees[poly_cnt] = -1;
	return new_poly;
}

int PolyEvaluate(int x, poly_t poly) {
	int summ = 0;
	int cnt = 0;
	while (poly.degrees[cnt] != -1) {
		summ += (poly.coefficients[cnt] * pow(x, poly.degrees[cnt]));
		cnt++;
	}
	return summ;
}

int PolyElement(int x, poly_t poly) {
	return poly.coefficients[x];
}

poly_t PolyFromInt(int n, int * str ){
	poly_t new_poly;
	new_poly.degrees = malloc(sizeof(int));
	new_poly.coefficients = str;
	int cnt = 0;
	int num = n;
	while (cnt !=n) {
		num--;
		new_poly.degrees[cnt] = num;
		cnt++;
	}
	new_poly.degrees[cnt] = -1;
	return new_poly;
}