void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
  iVar2 = iVar1 + -2;
  iVar3 = (x + -1) - iVar2;
  for (local_10 = x + -2; iVar2 < local_10; local_10 = local_10 + -1) {
    if (*(int *)(param_1 + (longlong)local_10 * 4) == *(int *)(param_1 + (longlong)iVar2 * 4)) {
      *(undefined4 *)(param_1 + (longlong)x * 4 + -4) =
           *(undefined4 *)((longlong)iVar2 * 4 + param_1);
    }
  }
  if (*(int *)(param_1 + (longlong)x * 4 + -4) != *(int *)(param_1 + (longlong)iVar2 * 4)) {
    for (local_c = *(int *)(param_1 + (longlong)x * 4 + -4) + -3;
        *(int *)(param_1 + (longlong)iVar2 * 4) + -1 <= local_c; local_c = local_c + -1) {
      if (*(int *)(param_1 + (longlong)local_c * 4) == *(int *)(param_1 + (longlong)iVar2 * 4)) {
        *(int *)(param_1 + (longlong)x * 4 + -4) = local_c + 2;
        break;
      }
      if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)iVar2 * 4)) {
        local_c = *(int *)(param_1 + (longlong)iVar2 * 4) + -1;
      }
      if (local_c == *(int *)(param_1 + (longlong)iVar2 * 4) + -1) {
        *(undefined4 *)(param_1 + (longlong)x * 4 + -4) =
             *(undefined4 *)((longlong)iVar2 * 4 + param_1);
      }
    }
  }
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    for (local_14 = 0; local_14 < iVar3; local_14 = local_14 + 1) {
      if ((((local_14 + x + -1 + local_c * iVar3) - iVar2) / iVar3) * iVar3 ==
          (local_14 + x + -1 + local_c * iVar3) - iVar2) {
        if (*(int *)(param_1 + (longlong)x * 4 + -4) == *(int *)(param_1 + (longlong)iVar2 * 4)) {
          *(undefined4 *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + 1) * iVar3) * 4) =
               *(undefined4 *)((longlong)(local_14 + x + -1 + local_c * iVar3) * 4 + param_1);
        }
        else {
          *(int *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + 1) * iVar3) * 4) =
               iVar3 + *(int *)(param_1 + (longlong)(local_14 + x + -1 + local_c * iVar3) * 4);
        }
      }
      else if (iVar1 + -1 <
               *(int *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + -1) * iVar3) * 4)) {
        *(int *)(param_1 + (longlong)(local_14 + x + -1 + local_c * iVar3) * 4) =
             iVar3 + *(int *)(param_1 + (longlong)(local_14 + x + -1 + (local_c + -1) * iVar3) * 4);
      }
      else {
        *(undefined4 *)(param_1 + (longlong)(local_14 + x + -1 + local_c * iVar3) * 4) =
             *(undefined4 *)((longlong)(local_14 + x + -1 + (local_c + -1) * iVar3) * 4 + param_1);
      }
    }
  }
  *(undefined4 *)(param_1 + (longlong)(param_2 * iVar3 + x + -1) * 4) = 0;
  return;
}
