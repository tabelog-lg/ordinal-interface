undefined8 coprime(int param_1,int param_2)

{
  int local_c;
  
  local_c = 2;
  while( true ) {
    if (param_1 + 1 < local_c) {
      return 0;
    }
    if ((param_1 == (param_1 / local_c) * local_c) && (param_2 == (param_2 / local_c) * local_c))
    break;
    local_c = local_c + 1;
  }
  return 1;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int*, int)
