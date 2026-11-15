void Ex(longlong param_1,int param_2)

{
  bool bVar1;
  undefined8 uVar2;
  int local_1788 [500];
  int local_fb8 [1002];
  undefined8 local_10;
  
  local_10 = 0x401de4;
  memset(local_fb8,0,2000);
  memset(local_1788,0,2000);
  local_fb8[0] = 1;
  local_1788[0] = 0;
  local_10 = CONCAT44(local_10._4_4_,x + -2);
  do {
    if ((int)local_10 < 0) {
LAB_00401f67:
      local_10._4_4_ = 1;
      do {
        if (x + -1 <= local_10._4_4_) {
          l = (x + -1) - local_1788[x + -1];
          if (local_fb8[x + -1] == 1) {
            for (local_10._4_4_ = x + -1; local_10._4_4_ < l * param_2 + x + -1;
                local_10._4_4_ = local_10._4_4_ + 1) {
              *(undefined4 *)(param_1 + (longlong)local_10._4_4_ * 4) =
                   *(undefined4 *)((longlong)(local_10._4_4_ - l) * 4 + param_1);
            }
          }
          else {
            Ex((longlong)local_fb8,param_2);
            for (local_10._4_4_ = x; local_10._4_4_ < l * param_2 + x + -1;
                local_10._4_4_ = local_10._4_4_ + 1) {
              local_1788[local_10._4_4_] = local_1788[local_10._4_4_ - l] + l;
            }
            for (local_10._4_4_ = x + -1; local_10._4_4_ < l * param_2 + x + -1;
                local_10._4_4_ = local_10._4_4_ + 1) {
              *(int *)(param_1 + (longlong)local_10._4_4_ * 4) =
                   local_fb8[local_10._4_4_] +
                   *(int *)(param_1 + (longlong)local_1788[local_10._4_4_] * 4);
            }
          }
          return;
        }
        if (*(int *)(param_1 + (longlong)local_10._4_4_ * 4) == 1) {
          local_fb8[local_10._4_4_] = 1;
          local_1788[local_10._4_4_] = -1;
          *(undefined4 *)(&pm + (longlong)local_10._4_4_ * 4) = 0xffffffff;
        }
        else {
          for (local_10._0_4_ = local_10._4_4_; -1 < (int)local_10;
              local_10._0_4_ = (int)local_10 + -1) {
            if (*(int *)(param_1 + (longlong)(int)local_10 * 4) <
                *(int *)(param_1 + (longlong)local_10._4_4_ * 4)) {
              uVar2 = pare(local_10._4_4_,(int)local_10,0x408820);
              if (((int)uVar2 != 1) ||
                 ((*(int *)(param_1 + (longlong)local_10._4_4_ * 4) -
                   *(int *)(param_1 + (longlong)(int)local_10 * 4) < local_fb8[x + -1] &&
                  (local_1788[x + -1] < local_10._4_4_)))) goto LAB_004020cc;
LAB_004020d5:
              bVar1 = true;
            }
            else {
LAB_004020cc:
              if ((int)local_10 == 0) goto LAB_004020d5;
              bVar1 = false;
            }
            if (bVar1) {
              local_fb8[local_10._4_4_] =
                   *(int *)(param_1 + (longlong)local_10._4_4_ * 4) -
                   *(int *)(param_1 + (longlong)(int)local_10 * 4);
              local_1788[local_10._4_4_] = (int)local_10;
              *(int *)(&pm + (longlong)local_10._4_4_ * 4) = (int)local_10 + 1;
              break;
            }
          }
        }
        local_10._4_4_ = local_10._4_4_ + 1;
      } while( true );
    }
    if (*(int *)(param_1 + (longlong)(int)local_10 * 4) < *(int *)(param_1 + (longlong)x * 4 + -4))
    {
      uVar2 = pare(x + -1,(int)local_10,0x408820);
      if ((int)uVar2 != 1) goto LAB_00401ec3;
      bVar1 = true;
    }
    else {
LAB_00401ec3:
      bVar1 = false;
    }
    if (bVar1) {
      local_fb8[x + -1] =
           *(int *)(param_1 + (longlong)x * 4 + -4) -
           *(int *)(param_1 + (longlong)(int)local_10 * 4);
      local_1788[x + -1] = (int)local_10;
      *(int *)(&pm + (longlong)(x + -1) * 4) = (int)local_10 + 1;
      goto LAB_00401f67;
    }
    local_10 = CONCAT44(local_10._4_4_,(int)local_10 + -1);
  } while( true );
}
