undefined8 pare(int param_1,int param_2,longlong param_3)

{
  int local_c;
  
  local_c = param_1;
  do {
    if (param_2 == *(int *)(param_3 + (longlong)local_c * 4) + -1) {
      return 1;
    }
    local_c = *(int *)(param_3 + (longlong)local_c * 4) + -1;
  } while (-1 < local_c);
  return 0;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)
