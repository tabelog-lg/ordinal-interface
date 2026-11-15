void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  undefined4 local_10;
  undefined4 local_c;
  
  iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4) + -2;
  iVar2 = (x + -1) - iVar1;
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < iVar2; local_10 = local_10 + 1) {
      if ((((local_10 + x + -1 + local_c * iVar2) - iVar1) / iVar2) * iVar2 ==
          (local_10 + x + -1 + local_c * iVar2) - iVar1) {
        *(undefined4 *)(param_1 + (longlong)(local_10 + x + -1 + local_c * iVar2) * 4) =
             *(undefined4 *)((longlong)(local_10 + x + -1 + (local_c + -1) * iVar2) * 4 + param_1);
      }
      else {
        *(int *)(param_1 + (longlong)(local_10 + x + -1 + local_c * iVar2) * 4) =
             iVar2 + *(int *)(param_1 + (longlong)(local_10 + x + -1 + (local_c + -1) * iVar2) * 4);
      }
    }
  }
  return;
}
