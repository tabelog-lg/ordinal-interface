undefined8 compare0(char *param_1,char *param_2)

{
  undefined8 uVar1;
  int local_7f8 [502];
  int *local_20;
  int *local_18;
  int local_c;
  
  memset(local_7f8,0,2000);
  local_18 = txar(param_1);
  for (local_c = 0; local_18[local_c] != 0; local_c = local_c + 1) {
    local_7f8[local_c] = local_18[local_c];
  }
  for (local_c = x + -1; 0 < local_c; local_c = local_c + -1) {
    if ((local_7f8[local_c + 1] == -1) && (local_7f8[local_c + -1] == local_7f8[local_c] + -1)) {
      dlt((longlong)local_7f8,local_c);
    }
  }
  local_20 = txar(param_2);
  local_c = x;
  while (local_c = local_c + -1, 0 < local_c) {
    if ((local_20[(longlong)local_c + 1] == -1) &&
       (local_20[(longlong)local_c + -1] == local_20[local_c] + -1)) {
      dlt((longlong)local_20,local_c);
    }
  }
  for (local_c = 0; local_7f8[local_c] == local_20[local_c]; local_c = local_c + 1) {
  }
  if (((local_7f8[local_c] == -1) || (local_20[local_c] <= local_7f8[local_c])) &&
     (local_20[local_c] != -1)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 2;
  }
  return uVar1;
}
