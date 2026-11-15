undefined8 maxbtw(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  local_c = param_3;
  do {
    local_c = local_c + -1;
    if (local_c < param_2) {
      return 1;
    }
  } while (*(int *)(param_1 + (longlong)local_c * 4) <= *(int *)(param_1 + (longlong)param_3 * 4));
  return 0;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)
