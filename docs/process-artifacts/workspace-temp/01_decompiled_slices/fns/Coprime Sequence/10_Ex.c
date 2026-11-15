void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  int local_fb8 [1001];
  int local_14;
  undefined8 local_10;
  
  local_10 = 0x401da9;
  memset(local_fb8,0,2000);
  local_fb8[0] = 0;
  local_10 = CONCAT44(local_10._4_4_,1);
  do {
    if (x <= (int)local_10) {
      local_10._4_4_ = local_fb8[x + -1];
      while( true ) {
        uVar4 = coprime(*(int *)(param_1 + (longlong)x * 4 + -4),
                        *(int *)(param_1 + (longlong)local_10._4_4_ * 4));
        if ((int)uVar4 != 1) break;
        local_10._4_4_ = local_fb8[local_10._4_4_];
      }
      l = (x + -1) - local_10._4_4_;
      iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
      iVar2 = *(int *)(param_1 + (longlong)local_10._4_4_ * 4);
      for (iVar3 = x + -1; iVar3 < l * param_2 + x + -1; iVar3 = iVar3 + 1) {
        *(int *)(param_1 + (longlong)iVar3 * 4) =
             (iVar1 - iVar2) + -1 + *(int *)(param_1 + (longlong)(iVar3 - l) * 4);
      }
      return;
    }
    if (*(int *)(param_1 + (longlong)(int)local_10 * 4) == 1) {
      local_fb8[(int)local_10] = -1;
    }
    else {
      for (local_14 = (int)local_10; -1 < local_14; local_14 = local_14 + -1) {
        if (*(int *)(param_1 + (longlong)local_14 * 4) <
            *(int *)(param_1 + (longlong)(int)local_10 * 4)) {
          local_fb8[(int)local_10] = local_14;
          break;
        }
      }
    }
    local_10 = CONCAT44(local_10._4_4_,(int)local_10 + 1);
  } while( true );
}
