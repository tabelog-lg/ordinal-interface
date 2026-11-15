void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  bool bVar3;
  int iVar4;
  undefined8 uVar5;
  int local_1f78 [500];
  int local_17a8 [500];
  int local_fd8 [1003];
  int local_2c;
  uint local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401e53;
  memset(local_fd8,0,2000);
  memset(local_17a8,0,2000);
  memset(local_1f78,0,2000);
  local_2c = 0;
  local_fd8[0] = 1;
  local_17a8[0] = 1;
  for (local_28 = 1; (int)local_28 < x; local_28 = local_28 + 1) {
    if (*(int *)(param_1 + (longlong)(int)local_28 * 4) ==
        *(int *)(param_1 + (longlong)(int)local_28 * 4 + -4) + 1) {
      local_17a8[local_2c] = local_17a8[local_2c] + 1;
    }
    else {
      local_2c = local_2c + 1;
      local_fd8[local_2c] = *(int *)(param_1 + (longlong)(int)local_28 * 4);
      local_17a8[local_2c] = 1;
      local_1f78[local_2c] = local_28;
    }
  }
  if (local_17a8[local_2c] == 1) {
    for (local_28 = local_2c; local_fd8[local_2c] <= local_fd8[(int)local_28];
        local_28 = local_28 + -1) {
    }
    local_14 = local_fd8[(int)local_28];
    local_18 = (local_fd8[local_2c] - local_fd8[(int)local_28]) + 1;
    local_1c = local_28;
    local_20 = local_fd8[local_2c] - local_fd8[(int)local_28];
  }
  else {
    local_14 = local_fd8[local_2c];
    local_20 = local_17a8[local_2c] + -1;
    local_1c = local_2c;
    local_18 = local_17a8[local_2c] + -1;
  }
  if (local_20 == 1) {
    local_28 = x - 2;
    while (*(int *)(param_1 + (longlong)x * 4 + -4) <=
           *(int *)(param_1 + (longlong)(int)local_28 * 4)) {
      local_28 = local_28 - 1;
    }
    local_10 = (ulonglong)local_28 << 0x20;
  }
  else if (local_1c == 0) {
    local_10 = 0;
  }
  else {
    local_10 = CONCAT44(local_10._4_4_,1);
    while ((int)local_10 < local_20) {
      local_28 = local_1c + -1;
LAB_0040215d:
      if ((int)local_28 < 0) goto LAB_00402304;
      if ((local_fd8[(int)local_28] < local_14) && (local_17a8[(int)local_28] <= local_18)) {
        uVar5 = minbtw(param_1,local_1f78[(int)local_28],local_1f78[local_1c]);
        if ((int)uVar5 != 1) goto LAB_00402246;
        if (local_18 <= local_17a8[(int)local_28]) {
          if (local_14 - local_fd8[(int)local_28] < local_20) {
            uVar5 = maxbtw(param_1,local_1f78[(int)local_28],local_1f78[local_18 + local_1c + -1]);
            if ((int)uVar5 == 1) goto LAB_0040223f;
          }
          goto LAB_00402246;
        }
LAB_0040223f:
        bVar3 = true;
      }
      else {
LAB_00402246:
        bVar3 = false;
      }
      if (!bVar3) {
        local_28 = local_28 + -1;
        goto LAB_0040215d;
      }
      if ((int)local_10 == 1) {
        local_24 = 1;
        while( true ) {
          uVar5 = minbtw(param_1,local_1f78[(int)(local_24 + local_28)],x + -1);
          if ((int)uVar5 != 0) break;
          local_24 = local_24 + 1;
        }
        local_10 = CONCAT44(local_1f78[(int)(local_24 + local_28)],(int)local_10);
      }
      local_14 = local_fd8[(int)local_28];
      local_18 = local_17a8[(int)local_28];
      local_1c = local_28;
LAB_00402304:
      if (local_28 == -1) {
        local_10 = 0;
        break;
      }
      local_10 = CONCAT44(local_10._4_4_,(int)local_10 + 1);
    }
  }
  iVar4 = (x + -1) - local_10._4_4_;
  iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
  iVar2 = *(int *)(param_1 + (longlong)local_10._4_4_ * 4);
  for (local_28 = x + -1; (int)local_28 < param_2 * iVar4 + x + -1; local_28 = local_28 + 1) {
    *(int *)(param_1 + (longlong)(int)local_28 * 4) =
         (iVar1 - iVar2) + -1 + *(int *)(param_1 + (longlong)(int)(local_28 - iVar4) * 4);
  }
  return;
}
