void Ex(longlong param_1,int param_2)

{
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  
  local_c = -1;
  local_10 = 0;
  local_14 = x;
  while ((local_14 = local_14 + -1, -1 < local_14 && (local_c == -1))) {
    if (*(int *)(param_1 + (longlong)local_14 * 4) == *(int *)(param_1 + (longlong)x * 4 + -4) + -1)
    {
      if (local_10 == md + -1) {
        local_c = local_14;
      }
      else {
        local_10 = local_10 + 1;
      }
    }
  }
  if (local_c == -1) {
    for (local_18 = 0; local_18 < x; local_18 = local_18 + 1) {
      if (*(int *)(param_1 + (longlong)local_18 * 4) ==
          *(int *)(param_1 + (longlong)x * 4 + -4) + -1) {
        local_c = local_18;
      }
    }
  }
  local_c = (x + -1) - local_c;
  for (local_1c = x + -1; local_1c < param_2 * local_c + x + -1; local_1c = local_1c + 1) {
    *(undefined4 *)(param_1 + (longlong)local_1c * 4) =
         *(undefined4 *)((longlong)(local_1c - local_c) * 4 + param_1);
  }
  x = param_2 * local_c + x + -1;
  return;
}
