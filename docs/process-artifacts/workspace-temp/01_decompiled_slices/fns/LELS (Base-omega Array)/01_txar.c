int * txar(char *param_1)

{
  int iVar1;
  size_t sVar2;
  longlong lVar3;
  int *piVar4;
  double dVar5;
  int local_78 [21];
  int local_24;
  int local_20;
  int local_1c;
  
  piVar4 = local_78;
  for (lVar3 = 10; lVar3 != 0; lVar3 = lVar3 + -1) {
    piVar4[0] = 0;
    piVar4[1] = 0;
    piVar4 = piVar4 + 2;
  }
  sVar2 = strlen(param_1);
  local_24 = (int)sVar2;
  local_1c = 0;
  for (local_20 = 0; local_20 < local_24; local_20 = local_20 + iVar1) {
    iVar1 = atoi(param_1 + local_20);
    local_78[local_1c] = iVar1;
    dVar5 = std::log10<int>(local_78[local_1c] * 100 + 1);
    iVar1 = max2((int)dVar5,2);
    local_1c = local_1c + 1;
  }
  return local_78;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// txma(char*)
