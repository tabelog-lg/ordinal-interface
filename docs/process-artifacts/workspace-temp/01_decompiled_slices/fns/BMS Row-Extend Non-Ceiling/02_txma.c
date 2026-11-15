longlong * txma(char *param_1)

{
  char *pcVar1;
  char local_ec58 [48];
  char local_ec28 [10000];
  int local_c518 [12000];
  longlong local_998 [302];
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  int *local_18;
  int local_10;
  int local_c;
  
  local_10 = 0x4016e4;
  local_c = 0;
  local_24 = 0;
  local_28 = 0;
  memset(local_c518,0,48000);
  local_ec58[0] = '\0';
  local_ec58[1] = '\0';
  local_ec58[2] = '\0';
  local_ec58[3] = '\0';
  local_ec58[4] = '\0';
  local_ec58[5] = '\0';
  local_ec58[6] = '\0';
  local_ec58[7] = '\0';
  local_ec58[8] = '\0';
  local_ec58[9] = '\0';
  local_ec58[10] = '\0';
  local_ec58[0xb] = '\0';
  local_ec58[0xc] = '\0';
  local_ec58[0xd] = '\0';
  local_ec58[0xe] = '\0';
  local_ec58[0xf] = '\0';
  local_ec58[0x10] = '\0';
  local_ec58[0x11] = '\0';
  local_ec58[0x12] = '\0';
  local_ec58[0x13] = '\0';
  local_ec58[0x14] = '\0';
  local_ec58[0x15] = '\0';
  local_ec58[0x16] = '\0';
  local_ec58[0x17] = '\0';
  local_ec58[0x18] = '\0';
  local_ec58[0x19] = '\0';
  local_ec58[0x1a] = '\0';
  local_ec58[0x1b] = '\0';
  local_ec58[0x1c] = '\0';
  local_ec58[0x1d] = '\0';
  local_ec58[0x1e] = '\0';
  local_ec58[0x1f] = '\0';
  local_ec58[0x20] = '\0';
  local_ec58[0x21] = '\0';
  local_ec58[0x22] = '\0';
  local_ec58[0x23] = '\0';
  local_ec58[0x24] = '\0';
  local_ec58[0x25] = '\0';
  local_ec58[0x26] = '\0';
  local_ec58[0x27] = '\0';
  strcpy(local_ec28,param_1);
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_20 = strchr(local_ec28,0x28);
    local_10 = 0;
    while( true ) {
      local_20 = local_20 + 1;
      pcVar1 = strchr(local_ec28,0x29);
      if (pcVar1 <= local_20) break;
      local_ec58[local_10] = *local_20;
      local_10 = local_10 + 1;
    }
    local_18 = txar(local_ec58);
    for (local_10 = 0; local_10 < 0x28; local_10 = local_10 + 1) {
      local_c518[(longlong)local_c * 0x28 + (longlong)local_10] = *local_18;
      local_18 = local_18 + 1;
    }
    local_998[local_c] = (longlong)(local_c518 + (longlong)local_c * 0x28);
    x = x + 1;
    for (local_10 = 0; local_10 < 0x28; local_10 = local_10 + 1) {
      local_ec58[local_10] = '\0';
    }
    pcVar1 = strchr(local_ec28,0x28);
    *pcVar1 = ',';
    pcVar1 = strchr(local_ec28,0x29);
    if (pcVar1[1] == '\0') break;
    pcVar1 = strchr(local_ec28,0x29);
    *pcVar1 = ',';
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_998[local_c] = (longlong)(local_c518 + (longlong)local_c * 0x28);
  }
  return local_998;
}



// maout(int**, int, int)
