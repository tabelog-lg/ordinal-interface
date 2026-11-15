undefined8 minbtw(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  local_c = param_2;
  do {
    local_c = local_c + 1;
    if (param_3 < local_c) {
      return 1;
    }
  } while (*(int *)(param_1 + (longlong)param_2 * 4) <= *(int *)(param_1 + (longlong)local_c * 4));
  return 0;
}



// maxbtw(int*, int, int)
