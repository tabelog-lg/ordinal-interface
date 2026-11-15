void Ex(longlong param_1,int param_2)

{
  bool bVar1;
  undefined7 extraout_var;
  int local_fb8 [1001];
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x402089;
  memset(local_fb8,0,2000);
  local_10._4_4_ = x;
  if (*(int *)(param_1 + (longlong)x * 4 + -4) < 1) {
    do {
      local_10._4_4_ = local_10._4_4_ + -1;
    } while (*(int *)(param_1 + (longlong)local_10._4_4_ * 4) == -1);
  }
  else {
    do {
      do {
        local_10._4_4_ = local_10._4_4_ + -1;
      } while (*(int *)(param_1 + (longlong)x * 4 + -4) <=
               *(int *)(param_1 + (longlong)local_10._4_4_ * 4));
    } while (*(int *)(param_1 + (longlong)local_10._4_4_ * 4) < 0);
  }
  local_10._0_4_ = (x + -1) - local_10._4_4_;
  if (*(int *)(param_1 + (longlong)x * 4 + -4) < 1) {
    for (local_14 = 0; local_14 <= local_10._4_4_; local_14 = local_14 + 1) {
      local_fb8[local_14] = *(int *)(param_1 + (longlong)local_14 * 4);
    }
    for (local_14 = local_10._4_4_ + 1; local_14 <= param_2 + local_10._4_4_;
        local_14 = local_14 + 1) {
      local_fb8[local_14] = local_fb8[local_14 + -1] + 1;
    }
    local_14 = local_14 + -1;
    local_10 = CONCAT44(local_14,(int)local_10);
    local_fb8[(int)local_10 + local_14 + -1] = local_fb8[local_14];
    local_14 = 1;
    while( true ) {
      if ((int)local_10 <= local_14) break;
      local_fb8[local_14 + (int)local_10 + local_10._4_4_ + -1] = -1;
      local_fb8[((int)local_10 + local_10._4_4_ + -1) - local_14] = -1;
      local_14 = local_14 + 1;
    }
    local_10 = CONCAT44(local_10._4_4_,local_14 + (int)local_10 + local_10._4_4_ + -1);
    for (local_14 = 0; local_14 < 500; local_14 = local_14 + 1) {
      *(undefined4 *)(param_1 + (longlong)local_14 * 4) = 0;
    }
    for (local_14 = 0; local_14 < 500; local_14 = local_14 + 1) {
      *(int *)((longlong)local_14 * 4 + param_1) = local_fb8[local_14];
    }
  }
  else {
    for (local_14 = x + -1; local_14 < param_2 * (int)local_10 + x + -1; local_14 = local_14 + 1) {
      *(undefined4 *)(param_1 + (longlong)local_14 * 4) =
           *(undefined4 *)((longlong)(local_14 - (int)local_10) * 4 + param_1);
    }
    local_10 = CONCAT44(local_10._4_4_,local_14);
  }
  for (local_14 = (int)local_10; 0 < local_14; local_14 = local_14 + -1) {
    if (((*(int *)(param_1 + ((longlong)local_14 + 1) * 4) == -1) &&
        (*(int *)(param_1 + (longlong)local_14 * 4 + -4) ==
         *(int *)(param_1 + (longlong)local_14 * 4) + -1)) &&
       (bVar1 = po(param_1,local_14), (int)CONCAT71(extraout_var,bVar1) != 0)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (bVar1) {
      dlt(param_1,local_14);
    }
  }
  return;
}
