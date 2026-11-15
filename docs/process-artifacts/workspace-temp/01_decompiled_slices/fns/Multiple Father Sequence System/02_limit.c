int * limit(char *param_1)

{
  int iVar1;
  undefined1 local_bd8 [1008];
  int local_7e8 [503];
  int local_c;
  
  memset(local_7e8,0,2000);
  memset(local_bd8,0,1000);
  local_7e8[0] = 1;
  local_c = 1;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 <= local_c) break;
    local_7e8[local_c] = local_c + 1;
    local_c = local_c + 1;
  }
  return local_7e8;
}



// type0(char*)
