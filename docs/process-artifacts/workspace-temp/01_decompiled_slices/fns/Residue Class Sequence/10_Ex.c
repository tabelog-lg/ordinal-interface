void Ex(longlong param_1,int param_2)

{
  undefined8 uVar1;
  int local_fd8 [1003];
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401de7;
  memset(local_fd8,0,2000);
  local_fd8[0] = -1;
  for (local_1c = 1; local_1c < x; local_1c = local_1c + 1) {
    if (*(int *)(param_1 + (longlong)local_1c * 4) == 1) {
      local_fd8[local_1c] = -1;
    }
    else {
      for (local_20 = local_1c; -1 < local_20; local_20 = local_20 + -1) {
        if (*(int *)(param_1 + (longlong)local_20 * 4) < *(int *)(param_1 + (longlong)local_1c * 4))
        {
          local_fd8[local_1c] = local_20;
          break;
        }
      }
    }
  }
  local_2c = *(int *)(param_1 + (longlong)x * 4 + -4) -
             *(int *)(param_1 + (longlong)local_fd8[x + -1] * 4);
  local_24 = 0;
  local_10 = CONCAT44(local_10._4_4_,local_fd8[x + -1]);
  while ((int)local_10 != -1) {
    local_24 = 1;
    for (local_14 = 0; local_14 < local_2c; local_14 = local_14 + 1) {
      uVar1 = intd(param_1 + (longlong)(int)local_10 * 4,local_14,local_2c);
      local_24 = local_24 * (int)uVar1;
    }
    if (local_24 == 1) break;
    local_10 = CONCAT44(local_10._4_4_,local_fd8[(int)local_10]);
  }
  local_18 = 1 - local_2c;
  while( true ) {
    local_28 = x + -1;
    while ((-1 < local_28 &&
           (*(int *)(param_1 + (longlong)local_28 * 4) % local_2c != local_18 + local_2c))) {
      local_28 = local_fd8[local_28];
    }
    if (local_28 == -1) break;
    local_18 = local_18 + 1;
  }
  if ((int)local_10 == -1) {
    local_18 = *(int *)(param_1 + (longlong)x * 4 + -4) - local_18;
  }
  else {
    local_18 = *(int *)(param_1 + (longlong)x * 4 + -4) -
               *(int *)(param_1 + (longlong)(int)local_10 * 4);
  }
  l = (x + -1) - (int)local_10;
  *(int *)(param_1 + (longlong)x * 4 + -4) = *(int *)(param_1 + (longlong)x * 4 + -4) + -1;
  for (local_1c = x; local_1c < l * param_2 + x + -1; local_1c = local_1c + 1) {
    *(int *)(param_1 + (longlong)local_1c * 4) =
         local_18 + -1 + *(int *)(param_1 + (longlong)(local_1c - l) * 4);
  }
  return;
}
