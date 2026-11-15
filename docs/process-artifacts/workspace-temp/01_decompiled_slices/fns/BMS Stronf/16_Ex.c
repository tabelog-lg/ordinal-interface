void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int *piVar3;
  undefined8 uVar4;
  longlong lVar5;
  int local_98 [22];
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  
  piVar3 = local_98;
  for (lVar5 = 10; lVar5 != 0; lVar5 = lVar5 + -1) {
    piVar3[0] = 0;
    piVar3[1] = 0;
    piVar3 = piVar3 + 2;
  }
  for (local_30 = 1; local_30 < x; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < y; local_34 = local_34 + 1) {
      if (*(int *)(param_1 + (longlong)local_30 * 0x50) != 0) {
        iVar2 = *(int *)((longlong)local_30 * 0x50 + param_1 + (longlong)local_34 * 4);
        piVar3 = par((int *)(param_1 + (longlong)local_30 * 0x50),
                     (int)((longlong)local_30 * 0x50 >> 2));
        iVar2 = max2(iVar2 - *(int *)((((longlong)piVar3 - param_1 >> 2) / 0x14) * 0x50 + param_1 +
                                     (longlong)local_34 * 4),0);
        *(int *)(&ac + ((longlong)local_30 * 0x14 + (longlong)local_34) * 4) = iVar2;
      }
    }
  }
  local_2c = 0;
  while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) != 0) {
    local_2c = local_2c + 1;
  }
  local_2c = local_2c + -1;
  *(int *)(&ac + ((longlong)(x + -1) * 0x14 + (longlong)local_2c) * 4) =
       *(int *)(&ac + ((longlong)(x + -1) * 0x14 + (longlong)local_2c) * 4) + -1;
  piVar3 = par((int *)((longlong)local_2c * 4 + (longlong)x * 0x50 + -0x50 + param_1),
               (int)((longlong)local_2c * 4 + (longlong)x * 0x50 + -0x50 >> 2));
  local_3c = (int)(((longlong)piVar3 - param_1 >> 2) / 0x14);
  for (local_38 = local_2c;
      (*(int *)((longlong)local_3c * 0x50 + param_1 + (longlong)local_38 * 4) <
       *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) && (-1 < local_38));
      local_38 = local_38 + -1) {
  }
  local_38 = local_38 + 1;
  for (local_34 = 0; local_34 < local_2c; local_34 = local_34 + 1) {
    local_98[local_34] =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_34 * 4) -
         *(int *)((longlong)local_3c * 0x50 + param_1 + (longlong)local_34 * 4);
  }
  local_40 = (x + -1) - local_3c;
  if ((x == 2) && (y != 1)) {
    y = y + -1;
  }
  *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) =
       *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_2c * 4) + -1;
  local_34 = local_2c;
  while (local_34 = local_34 + 1, local_34 < y) {
    *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_34 * 4) =
         *(undefined4 *)((longlong)local_3c * 0x50 + param_1 + (longlong)local_34 * 4);
  }
  for (local_30 = x; local_30 <= param_2 * local_40 + x; local_30 = local_30 + 1) {
    for (local_34 = 0; local_34 < y; local_34 = local_34 + 1) {
      if (local_2c == local_38) {
        iVar2 = *(int *)((longlong)(local_30 - local_40) * 0x50 + param_1 + (longlong)local_34 * 4);
        iVar1 = local_98[local_34];
        uVar4 = asmt((int *)((longlong)local_34 * 4 +
                            (longlong)(local_30 - local_40) * 0x50 + param_1),local_3c,
                     (int)((longlong)local_34 * 4 + (longlong)(local_30 - local_40) * 0x50 >> 2));
        *(int *)((longlong)local_30 * 0x50 + param_1 + (longlong)local_34 * 4) =
             iVar1 * (int)uVar4 + iVar2;
      }
      else {
        *(int *)((longlong)local_30 * 0x50 + param_1 + (longlong)local_34 * 4) =
             *(int *)(&ac + ((longlong)(local_30 - local_40) * 0x14 + (longlong)local_34) * 4) +
             *(int *)((longlong)local_30 * 0x50 + -0x50 + param_1 + (longlong)local_34 * 4);
        *(undefined4 *)(&ac + ((longlong)local_30 * 0x14 + (longlong)local_34) * 4) =
             *(undefined4 *)
              (&ac + ((longlong)(local_30 - local_40) * 0x14 + (longlong)local_34) * 4);
      }
    }
  }
  x = param_2 * local_40 + x + -1;
  return;
}
