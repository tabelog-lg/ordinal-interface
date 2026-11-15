undefined8 compa(longlong param_1,longlong param_2)

{
  int local_c;
  
  local_c = y;
  while( true ) {
    local_c = local_c + -1;
    if (local_c < 0) {
      return 0;
    }
    if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4))
    break;
    if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
      return 1;
    }
  }
  return 0xffffffff;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// limit(char*)
