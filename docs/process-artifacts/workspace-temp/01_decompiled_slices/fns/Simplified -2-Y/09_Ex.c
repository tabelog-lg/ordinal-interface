void Ex(longlong param_1,int param_2)

{
  int iVar1;
  undefined4 local_c;
  
  iVar1 = *(int *)(param_1 + (longlong)x * 4 + -4);
  for (local_c = x + -1; local_c - x < param_2 + -1; local_c = local_c + 1) {
    *(int *)(param_1 + (longlong)local_c * 4) = iVar1 + -1;
  }
  return;
}
