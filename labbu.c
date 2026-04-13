#include <stdio.h>

void tira2(int *x, int *y){
    *x = *x - 2;
    *y = *y - 2;
  };
int main() {
  //variáveis
    int x, y;

    x = 10;
    y = 5;

    printf("%d\n", x);

    printf("%d\n", y);

    tira2(&x , &y);
    printf("%d\n", x);

    printf("%d", y);




  return 0;
}
