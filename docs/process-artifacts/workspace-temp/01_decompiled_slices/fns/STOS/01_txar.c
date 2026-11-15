int * txar(char *param_1)

{
  int iVar1;
  size_t sVar2;
  double dVar3;
  int local_7e8 [501];
  int local_14;
  int local_10;
  int local_c;
  
  memset(local_7e8,0,2000);
  sVar2 = strlen(param_1);
  local_14 = (int)sVar2;
  local_c = 0;
  local_10 = 0;
  while (local_10 < local_14) {
    if (param_1[local_10] == 'w') {
      local_7e8[local_c] = -1;
      local_10 = local_10 + 2;
    }
    else {
      iVar1 = atoi(param_1 + local_10);
      local_7e8[local_c] = iVar1;
      dVar3 = std::log10<int>(local_7e8[local_c] * 100 + 1);
      local_10 = local_10 + (int)dVar3;
    }
    local_c = local_c + 1;
  }
  x = local_c;
  return local_7e8;
}



// limit(char*)
