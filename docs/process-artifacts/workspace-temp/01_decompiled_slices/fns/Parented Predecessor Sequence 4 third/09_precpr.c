undefined8 precpr(longlong param_1,longlong param_2,int param_3)

{
  int local_c;
  
  local_c = 0;
  while( true ) {
    if (param_3 < local_c) {
      return 0;
    }
    if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4))
    break;
    if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
      return 1;
    }
    local_c = local_c + 1;
  }
  return 2;
}



// Ex(int*, int)
