undefined8 comp(longlong param_1,longlong param_2)

{
  undefined8 uVar1;
  undefined4 local_c;
  
  local_c = 0;
  while ((local_c < 300 &&
         (*(int *)(param_1 + (longlong)local_c * 4) == *(int *)(param_2 + (longlong)local_c * 4))))
  {
    local_c = local_c + 1;
  }
  if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4)) {
    uVar1 = 0xffffffff;
  }
  else if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



// max2(int, int)
