bool po(longlong param_1,int param_2)

{
  int local_c;
  
  local_c = param_2;
  do {
    local_c = local_c + 1;
  } while (*(int *)(param_1 + (longlong)local_c * 4) < 0);
  return *(int *)(param_1 + (longlong)local_c * 4) <= *(int *)(param_1 + (longlong)param_2 * 4);
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)
