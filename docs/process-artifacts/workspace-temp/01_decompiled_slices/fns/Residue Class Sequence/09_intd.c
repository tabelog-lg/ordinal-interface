undefined8 intd(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  local_c = 0;
  while( true ) {
    if (*(int *)(param_1 + (longlong)local_c * 4) == 0) {
      return 0;
    }
    if (param_2 == *(int *)(param_1 + (longlong)local_c * 4) % param_3) break;
    local_c = local_c + 1;
  }
  return 1;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)
