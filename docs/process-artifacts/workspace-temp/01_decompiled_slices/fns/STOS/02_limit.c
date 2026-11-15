void limit(char *param_1)

{
  int iVar1;
  char local_bd8 [1008];
  undefined1 local_7e8 [2012];
  int local_c;
  
  memset(local_7e8,0,2000);
  memset(local_bd8,0,1000);
  local_bd8[0] = '1';
  local_bd8[1] = 0x2c;
  local_c = 1;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 < local_c) break;
    local_bd8[local_c * 2] = 'w';
    local_bd8[local_c * 2 + 1] = ',';
    local_c = local_c + 1;
  }
  local_bd8[local_c * 2 + -1] = '\0';
  puts(local_bd8);
  return;
}



// type0(char*)
