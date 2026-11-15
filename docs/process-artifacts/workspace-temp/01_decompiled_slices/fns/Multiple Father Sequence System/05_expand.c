int * expand(char *param_1,char *param_2)

{
  int iVar1;
  int *piVar2;
  int local_c;
  
  iVar1 = atoi(param_1);
  piVar2 = txar(param_2);
  for (local_c = 1; piVar2[local_c] != 0; local_c = local_c + 1) {
  }
  x = local_c;
  for (local_c = 0; local_c < 500; local_c = local_c + 1) {
    *(int *)(&pm + (longlong)local_c * 4) = local_c;
  }
  if (iVar1 == 0) {
    piVar2[(longlong)x + -1] = 0;
  }
  else {
    Ex((longlong)piVar2,iVar1);
  }
  return piVar2;
}



// compare0(char*, char*)
