void Ex(longlong param_1,int param_2)

{
  uint uVar1;
  int *piVar2;
  pair<int,int> local_1f88 [4];
  int iStack_1f84;
  pair<int,int> local_1f80 [3992];
  int local_fe8 [1000];
  undefined8 local_48;
  undefined4 local_40;
  undefined4 local_3c;
  undefined8 local_38;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401d56;
  memset(local_fe8,0,2000);
  memset(local_1f88,0,4000);
  x = x + -1;
  piVar2 = (int *)(param_1 + (longlong)x * 4);
  *piVar2 = *piVar2 + -1;
  local_40 = 0;
  local_3c = 1;
  local_48 = std::make_pair<int,int>(&local_3c,&local_40);
  std::pair<int,int>::operator=(local_1f80,(longlong)&local_48);
  for (local_14 = 2; local_14 <= x; local_14 = local_14 + 1) {
    for (local_18 = 1; local_18 < local_14; local_18 = local_18 + 1) {
      if (*(int *)(param_1 + (longlong)local_18 * 4) <= *(int *)(param_1 + (longlong)local_14 * 4))
      {
        local_fe8[local_14] = local_18;
        local_30 = *(int *)(param_1 + (longlong)local_14 * 4) %
                   *(int *)(param_1 + (longlong)local_18 * 4);
        local_2c = *(int *)(param_1 + (longlong)local_14 * 4) /
                   *(int *)(param_1 + (longlong)local_18 * 4);
        local_38 = std::make_pair<int,int>(&local_2c,&local_30);
        std::pair<int,int>::operator=(local_1f88 + (longlong)local_14 * 8,(longlong)&local_38);
      }
    }
  }
  local_1c = local_fe8[x];
  do {
    if (local_1c == 0) {
LAB_00401ffe:
      local_28 = *(int *)(local_1f88 + (longlong)x * 8) -
                 *(int *)(local_1f88 + (longlong)(int)local_10 * 8);
      local_10._4_4_ = x;
      for (local_20 = 1; local_20 < param_2; local_20 = local_20 + 1) {
        for (local_24 = (int)local_10 + 1; local_24 <= x; local_24 = local_24 + 1) {
          local_10._4_4_ = local_10._4_4_ + 1;
          local_fe8[local_10._4_4_] = local_fe8[local_24] + (x - (int)local_10) * local_20;
          std::pair<int,int>::operator=
                    (local_1f88 + (longlong)local_10._4_4_ * 8,
                     (undefined4 *)(local_1f88 + (longlong)local_24 * 8));
          *(int *)(local_1f88 + (longlong)local_10._4_4_ * 8) =
               *(int *)(local_1f88 + (longlong)local_10._4_4_ * 8) + local_28 * local_20;
          *(int *)(param_1 + (longlong)local_10._4_4_ * 4) =
               *(int *)(param_1 + (longlong)local_fe8[local_10._4_4_] * 4) *
               *(int *)(local_1f88 + (longlong)local_10._4_4_ * 8) +
               (&iStack_1f84)[(longlong)local_10._4_4_ * 2];
        }
      }
      x = local_10._4_4_ + -2;
      return;
    }
    uVar1 = std::operator>=((int *)(local_1f88 + (longlong)x * 8),
                            (int *)(local_1f88 + (longlong)local_1c * 8));
    if ((char)uVar1 != '\0') {
      local_10 = CONCAT44(local_10._4_4_,local_1c);
      goto LAB_00401ffe;
    }
    local_1c = local_fe8[local_1c];
  } while( true );
}
