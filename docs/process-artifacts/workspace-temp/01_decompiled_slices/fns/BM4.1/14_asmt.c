undefined8 asmt(int *param_1,int param_2,int param_3,int param_4)

{
  longlong lVar1;
  undefined8 uVar2;
  int local_4c8 [301];
  int local_14;
  int *local_10;
  
  memset(local_4c8,0,0x4b0);
  if (param_4 < param_3 % 0x14) {
    uVar2 = 1;
  }
  else if (*param_1 == 0) {
    uVar2 = 0;
  }
  else {
    local_10 = param_1;
    local_14 = 0;
    while ((param_1 + -(longlong)param_3 < local_10 && (*local_10 != 0))) {
      local_10 = par(local_10,param_3 + (int)((longlong)local_10 - (longlong)param_1 >> 2));
      local_4c8[local_14] =
           (int)((((longlong)local_10 - (longlong)param_1 >> 2) + (longlong)param_3) / 0x14);
      if ((*local_10 == 0) &&
         (lVar1 = (((longlong)local_10 - (longlong)param_1 >> 2) + (longlong)param_3) / 0x14,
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
    uVar2 = 0;
  }
  return uVar2;
}



// Ex(int (*) [20], int)
