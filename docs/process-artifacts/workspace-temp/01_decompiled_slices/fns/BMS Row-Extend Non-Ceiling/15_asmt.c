undefined8 asmt(int *param_1,int param_2,int param_3)

{
  longlong lVar1;
  int local_4c8 [301];
  int local_14;
  int *local_10;
  
  memset(local_4c8,0,0x4b0);
  if (*param_1 != 0) {
    local_10 = param_1;
    local_14 = 0;
    while ((param_1 + -(longlong)param_3 < local_10 && (*local_10 != 0))) {
      local_10 = par(local_10,param_3 + (int)((longlong)local_10 - (longlong)param_1 >> 2));
      local_4c8[local_14] =
           (int)((((longlong)local_10 - (longlong)param_1 >> 2) + (longlong)param_3) / 0x28);
      if ((*local_10 == 0) &&
         (lVar1 = (((longlong)local_10 - (longlong)param_1 >> 2) + (longlong)param_3) / 0x28,
         lVar1 != param_2 && -1 < lVar1 - param_2)) {
        return 0;
      }
      local_14 = local_14 + 1;
    }
    for (local_14 = local_14 + 1; -1 < local_14; local_14 = local_14 + -1) {
      if (param_2 == local_4c8[local_14]) {
        return 1;
      }
    }
  }
  return 0;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int (*) [40], int)
