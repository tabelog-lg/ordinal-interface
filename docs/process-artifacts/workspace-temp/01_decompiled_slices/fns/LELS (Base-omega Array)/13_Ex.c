void Ex(longlong param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 local_5ed8;
  undefined8 local_5e88 [10];
  int local_5e38 [6000];
  int local_78;
  int local_74;
  undefined8 *local_70;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  longlong local_20;
  
  local_20 = 0x40252f;
  memset(local_5e38,0,24000);
  puVar5 = local_5e88;
  for (lVar4 = 10; lVar4 != 0; lVar4 = lVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  local_24 = 0;
  for (local_28 = 0; iVar1 = y, local_28 < x; local_28 = local_28 + 1) {
    do {
      local_2c = iVar1 + -1;
      if (local_2c < 0) goto LAB_00402762;
      if (*(int *)((longlong)local_28 * 0x50 + param_1 + (longlong)local_2c * 4) == 0) {
        local_5e38[(longlong)local_28 * 0x14 + (longlong)local_2c] = 0;
      }
      else {
        iVar1 = *(int *)((longlong)local_28 * 0x50 + param_1 + (longlong)local_2c * 4);
        lVar4 = par1(param_1 + (longlong)local_28 * 0x50);
        local_5e38[(longlong)local_28 * 0x14 + (longlong)local_2c] =
             iVar1 - *(int *)((longlong)local_2c * 4 + lVar4);
      }
      iVar1 = local_2c;
    } while (local_5e38[(longlong)local_28 * 0x14 + (longlong)local_2c] == 0);
    while (local_30 = iVar1 + -1, -1 < local_30) {
      local_5e38[(longlong)local_28 * 0x14 + (longlong)local_30] =
           *(int *)((longlong)local_28 * 0x50 + param_1 + (longlong)local_30 * 4);
      iVar1 = local_30;
    }
LAB_00402762:
  }
  puVar5 = &local_5ed8;
  for (lVar4 = 10; lVar4 != 0; lVar4 = lVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  local_5ed8._4_4_ = 1;
  local_70 = &local_5ed8;
  if ((local_5e38[(longlong)(x + -1) * 0x14] == 1) &&
     ((uVar3 = compa((longlong)local_70,(longlong)(local_5e38 + (longlong)(x + -1) * 0x14)),
      (int)uVar3 == 1 || (y == 1)))) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (bVar2) {
    local_20 = par1(param_1 + (longlong)x * 0x50 + -0x50);
  }
  else {
    local_20 = param_1 + (longlong)x * 0x50 + -0x50;
    while ((uVar3 = compa((longlong)(local_5e38 + (longlong)(x + -1) * 0x14),
                          (longlong)(local_5e38 + ((local_20 - param_1 >> 2) / 0x14) * 0x14)),
           (int)uVar3 < 1 && (lVar4 = par1(local_20), local_20 != lVar4))) {
      local_20 = par1(local_20);
    }
  }
  local_74 = (int)(((param_1 + (longlong)x * 0x50 + -0x50) - local_20 >> 2) / 0x14);
  local_34 = y;
  while (local_34 = local_34 + -1, -1 < local_34) {
    local_24 = local_24 + *(int *)(param_1 + 0x50 + (longlong)local_34 * 4);
  }
  if (((local_24 == 1) && (x == 2)) && (2 < y)) {
    y = y + -1;
  }
  local_3c = 0;
  local_40 = -1;
  local_78 = param_2;
  if (*(int *)(param_1 + (longlong)x * 0x50 + -0x50) == 0) {
    local_3c = 0;
    while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_3c * 4) == 0) {
      local_3c = local_3c + 1;
    }
    lVar4 = par1(param_1 + (longlong)x * 0x50 + -0x50);
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_3c + -1) * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_3c + -1) * 4) +
         *(int *)((longlong)local_3c * 4 + -4 + lVar4) + param_2;
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_3c * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_3c * 4) + -1;
    local_3c = 0;
    while (local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_3c] == 0) {
      local_3c = local_3c + 1;
    }
    local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_3c] =
         local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_3c] + -1;
    local_5e38[(longlong)(x + -1) * 0x14 + (longlong)(local_3c + -1)] = param_2;
    local_38 = 1;
  }
  else {
    local_5e38[(longlong)(x + -1) * 0x14] = local_5e38[(longlong)(x + -1) * 0x14] + -1;
    local_44 = 0;
    while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_44 * 4) == 0) {
      local_44 = local_44 + 1;
    }
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_44 * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_44 * 4) + -1;
    local_38 = param_2;
  }
  local_48 = x;
  do {
    if (local_38 * local_74 + x < local_48) {
      x = local_38 * local_74 + x + -1;
      return;
    }
    local_4c = -1;
    local_50 = -1;
    local_54 = 0;
    local_58 = -1;
    local_5c = -1;
    local_60 = y;
    do {
      local_60 = local_60 + -1;
      local_64 = y;
      if (local_60 < 0) goto LAB_00402fab;
      if ((local_40 == -1) && (local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_60] != 0)) {
        local_40 = local_60;
      }
      if ((local_58 == -1) &&
         (local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_60] != 0)) {
        local_58 = local_60;
      }
      if ((local_58 != -1) && (local_3c + -1 <= local_58)) {
        local_54 = local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_60] /
                   (local_5e38[(longlong)((x + -1) - local_74) * 0x14 + (longlong)local_60] + 1);
      }
      if ((local_5c == -1) &&
         (*(int *)((longlong)(local_48 - local_74) * 0x50 + param_1 + (longlong)local_60 * 4) != 0))
      {
        local_5c = local_60;
      }
    } while ((local_40 < local_5c) || (local_5c < 0));
    local_54 = 0;
LAB_00402fab:
    while (local_64 = local_64 + -1, -1 < local_64) {
      if ((local_54 < 1) || (local_74 + x + -1 <= local_48)) {
        local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] =
             local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_64];
      }
      else {
        if (local_64 < local_4c) {
          local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] =
               local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_64] * local_54;
        }
        else {
          local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] =
               local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_64] +
               local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_64] * local_54;
        }
        if ((local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_64] != 0) && (local_4c == -1)) {
          local_4c = local_64;
        }
      }
      if (local_64 < local_50) {
        *(int *)((longlong)local_48 * 0x50 + param_1 + (longlong)local_64 * 4) =
             local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64];
      }
      else {
        lVar4 = par1(param_1 + (longlong)(local_48 - local_74) * 0x50);
        *(int *)((longlong)local_48 * 0x50 + param_1 + (longlong)local_64 * 4) =
             local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] +
             *(int *)(((longlong)local_64 + (longlong)(local_74 * 0x14)) * 4 + lVar4);
      }
      if ((local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] != 0) && (local_50 == -1)) {
        local_50 = local_64;
      }
    }
    local_48 = local_48 + 1;
  } while( true );
}
