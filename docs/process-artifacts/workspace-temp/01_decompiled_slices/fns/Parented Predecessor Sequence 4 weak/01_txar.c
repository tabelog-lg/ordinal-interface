int * txar(char *param_1)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  undefined7 extraout_var;
  double dVar4;
  int local_7f8 [501];
  int local_24;
  int local_20;
  int local_1c;
  
  memset(local_7f8,0,2000);
  sVar3 = strlen(param_1);
  local_24 = (int)sVar3;
  local_1c = 0;
  local_20 = 0;
  while (local_20 < local_24) {
    iVar2 = atoi(param_1 + local_20);
    local_7f8[local_1c] = iVar2;
    iVar2 = local_7f8[local_1c];
    bVar1 = flzero(local_7f8[local_1c]);
    dVar4 = std::log10<int>(((int)CONCAT71(extraout_var,bVar1) + iVar2) * 100 + 1);
    local_20 = local_20 + (int)dVar4;
    local_7f8[local_1c] = local_7f8[local_1c] + 1;
    local_1c = local_1c + 1;
  }
  return local_7f8;
}



// limit(char*)
