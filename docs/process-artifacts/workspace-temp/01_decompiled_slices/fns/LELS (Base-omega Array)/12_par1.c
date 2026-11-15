longlong par1(longlong param_1)

{
  undefined8 uVar1;
  longlong local_18;
  int local_10;
  int local_c;
  
  local_c = 0;
  for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
    local_c = local_c + *(int *)(param_1 + (longlong)local_10 * 4);
  }
  local_18 = param_1;
  if (local_c != 0) {
    while (uVar1 = compa(local_18,param_1), -1 < (char)((ulonglong)uVar1 >> 0x18)) {
      local_18 = local_18 + -0x50;
    }
  }
  return local_18;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int (*) [20], int)
