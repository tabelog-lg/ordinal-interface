void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined8 uVar4;
  longlong lVar5;
  int local_c118 [12000];
  int local_598 [300];
  int local_e8 [42];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  undefined8 local_28;
  
  local_28 = 0x4029ad;
  piVar3 = local_e8;
  for (lVar5 = 0x14; lVar5 != 0; lVar5 = lVar5 + -1) {
    piVar3[0] = 0;
    piVar3[1] = 0;
    piVar3 = piVar3 + 2;
  }
  memset(local_598,0,0x4b0);
  memset(local_c118,0,48000);
  local_2c = 0;
  while (*(int *)((longlong)x * 0xa0 + -0xa0 + param_1 + (longlong)local_2c * 4) != 0) {
    local_2c = local_2c + 1;
  }
  local_2c = local_2c + -1;
  piVar3 = par((int *)((longlong)local_2c * 4 + (longlong)x * 0xa0 + -0xa0 + param_1),
               (int)((longlong)local_2c * 4 + (longlong)x * 0xa0 + -0xa0 >> 2));
  local_3c = (int)(((longlong)piVar3 - param_1 >> 2) / 0x28);
  for (local_38 = local_2c;
      (*(int *)((longlong)local_3c * 0xa0 + param_1 + (longlong)local_38 * 4) <
       *(int *)((longlong)x * 0xa0 + -0xa0 + param_1 + (longlong)local_2c * 4) && (-1 < local_38));
      local_38 = local_38 + -1) {
  }
  local_38 = local_38 + 1;
  for (local_34 = 0; local_34 < local_2c; local_34 = local_34 + 1) {
    local_e8[local_34] =
         *(int *)((longlong)x * 0xa0 + -0xa0 + param_1 + (longlong)local_34 * 4) -
         *(int *)((longlong)local_3c * 0xa0 + param_1 + (longlong)local_34 * 4);
  }
  local_40 = (x + -1) - local_3c;
  *(int *)((longlong)x * 0xa0 + -0xa0 + param_1 + (longlong)local_2c * 4) =
       *(int *)((longlong)x * 0xa0 + -0xa0 + param_1 + (longlong)local_2c * 4) + -1;
  for (local_34 = local_2c + 1; local_34 < 0x28; local_34 = local_34 + 1) {
    *(undefined4 *)((longlong)x * 0xa0 + -0xa0 + param_1 + (longlong)local_34 * 4) =
         *(undefined4 *)((longlong)local_3c * 0xa0 + param_1 + (longlong)local_34 * 4);
  }
  for (local_30 = x; local_30 <= param_2 * local_40 + x; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < 0x28; local_34 = local_34 + 1) {
      iVar1 = *(int *)((longlong)(local_30 - local_40) * 0xa0 + param_1 + (longlong)local_34 * 4);
      iVar2 = local_e8[local_34];
      uVar4 = asmt((int *)((longlong)local_34 * 4 + (longlong)(local_30 - local_40) * 0xa0 + param_1
                          ),local_3c,
                   (int)((longlong)local_34 * 4 + (longlong)(local_30 - local_40) * 0xa0 >> 2));
      *(int *)((longlong)local_30 * 0xa0 + param_1 + (longlong)local_34 * 4) =
           iVar2 * (int)uVar4 + iVar1;
    }
  }
  for (local_30 = 1; local_30 < param_2 * local_40 + x + -1; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < 0x28; local_34 = local_34 + 1) {
      if ((*(int *)((longlong)local_30 * 0xa0 + param_1 + (longlong)local_34 * 4) != 0) &&
         (*(int *)((longlong)local_30 * 0xa0 + param_1 + (longlong)(local_34 + 1) * 4) == 0)) {
        local_598[local_30] = local_34;
      }
      if (*(int *)((longlong)local_30 * 0xa0 + param_1 + (longlong)local_34 * 4) == 0) {
        local_c118[(longlong)local_30 * 0x28 + (longlong)local_34] = -1;
      }
      else {
        piVar3 = par((int *)((longlong)local_34 * 4 + (longlong)local_30 * 0xa0 + param_1),
                     (int)((longlong)local_34 * 4 + (longlong)local_30 * 0xa0 >> 2));
        local_c118[(longlong)local_30 * 0x28 + (longlong)local_34] =
             (int)(((longlong)piVar3 - param_1 >> 2) / 0x28);
      }
    }
  }
  for (local_30 = x; local_30 < param_2 * local_40 + x + -1; local_30 = local_30 + 1) {
    if (local_38 <= local_598[local_30]) {
      for (local_34 = 0x27; -1 < local_34; local_34 = local_34 + -1) {
        if ((local_34 - local_2c) + local_38 < 0) {
          local_c118[(longlong)local_30 * 0x28 + (longlong)local_34] =
               local_c118[(longlong)local_30 * 0x28];
        }
        else {
          local_c118[(longlong)local_30 * 0x28 + (longlong)local_34] =
               local_c118[(longlong)local_30 * 0x28 + (longlong)((local_34 - local_2c) + local_38)];
        }
      }
    }
  }
  for (local_30 = x; local_30 <= param_2 * local_40 + x; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < 0x28; local_34 = local_34 + 1) {
      if (local_c118[(longlong)local_30 * 0x28 + (longlong)local_34] < 0) {
        *(undefined4 *)((longlong)local_30 * 0xa0 + param_1 + (longlong)local_34 * 4) = 0;
      }
      else {
        *(int *)((longlong)local_30 * 0xa0 + param_1 + (longlong)local_34 * 4) =
             *(int *)((longlong)local_c118[(longlong)local_30 * 0x28 + (longlong)local_34] * 0xa0 +
                      param_1 + (longlong)local_34 * 4) + 1;
      }
    }
  }
  x = param_2 * local_40 + x + -1;
  return;
}
