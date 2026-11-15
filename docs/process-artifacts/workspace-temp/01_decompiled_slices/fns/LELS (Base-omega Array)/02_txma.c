longlong * txma(char *param_1)

{
  char *pcVar1;
  char local_8e98 [48];
  char local_8e68 [10000];
  int local_6758 [21];
  int aiStack_6704 [5979];
  longlong local_998 [302];
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  int *local_18;
  int local_10;
  int local_c;
  
  local_10 = 0x4016d3;
  local_c = 0;
  local_24 = 0;
  local_28 = 0;
  memset(local_6758,0,24000);
  local_8e98[0] = '\0';
  local_8e98[1] = '\0';
  local_8e98[2] = '\0';
  local_8e98[3] = '\0';
  local_8e98[4] = '\0';
  local_8e98[5] = '\0';
  local_8e98[6] = '\0';
  local_8e98[7] = '\0';
  local_8e98[8] = '\0';
  local_8e98[9] = '\0';
  local_8e98[10] = '\0';
  local_8e98[0xb] = '\0';
  local_8e98[0xc] = '\0';
  local_8e98[0xd] = '\0';
  local_8e98[0xe] = '\0';
  local_8e98[0xf] = '\0';
  local_8e98[0x10] = '\0';
  local_8e98[0x11] = '\0';
  local_8e98[0x12] = '\0';
  local_8e98[0x13] = '\0';
  local_8e98[0x14] = '\0';
  local_8e98[0x15] = '\0';
  local_8e98[0x16] = '\0';
  local_8e98[0x17] = '\0';
  local_8e98[0x18] = '\0';
  local_8e98[0x19] = '\0';
  local_8e98[0x1a] = '\0';
  local_8e98[0x1b] = '\0';
  local_8e98[0x1c] = '\0';
  local_8e98[0x1d] = '\0';
  local_8e98[0x1e] = '\0';
  local_8e98[0x1f] = '\0';
  local_8e98[0x20] = '\0';
  local_8e98[0x21] = '\0';
  local_8e98[0x22] = '\0';
  local_8e98[0x23] = '\0';
  local_8e98[0x24] = '\0';
  local_8e98[0x25] = '\0';
  local_8e98[0x26] = '\0';
  local_8e98[0x27] = '\0';
  strcpy(local_8e68,param_1);
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_20 = strchr(local_8e68,0x28);
    local_10 = 0;
    while( true ) {
      local_20 = local_20 + 1;
      pcVar1 = strchr(local_8e68,0x29);
      if (pcVar1 <= local_20) break;
      local_8e98[local_10] = *local_20;
      local_10 = local_10 + 1;
    }
    local_18 = txar(local_8e98);
    for (local_10 = 0; local_10 < 0x14; local_10 = local_10 + 1) {
      local_6758[(longlong)local_c * 0x14 + (longlong)local_10] = *local_18;
      local_18 = local_18 + 1;
    }
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
    if (x == 1) {
      y = 0x13;
      while ((0 < y && (local_6758[(longlong)y + 0x14] == 0))) {
        y = y + -1;
      }
      y = y + 2;
    }
    x = x + 1;
    for (local_10 = 0; local_10 < 0x28; local_10 = local_10 + 1) {
      local_8e98[local_10] = '\0';
    }
    pcVar1 = strchr(local_8e68,0x28);
    *pcVar1 = ',';
    pcVar1 = strchr(local_8e68,0x29);
    if (pcVar1[1] == '\0') break;
    pcVar1 = strchr(local_8e68,0x29);
    *pcVar1 = ',';
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
  }
  return local_998;
}



// maout(int**, int, int)
