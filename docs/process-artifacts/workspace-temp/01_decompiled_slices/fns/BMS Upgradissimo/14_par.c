int * par(int *param_1,int param_2)

{
  int iVar1;
  int *piVar2;
  int local_4c8 [301];
  int local_14;
  int local_10;
  int local_c;
  
  piVar2 = param_1;
  if (param_2 == (param_2 / 0x14) * 0x14) {
    while (p = piVar2, *param_1 <= *p) {
      piVar2 = p + -0x14;
    }
  }
  else {
    memset(local_4c8,0,0x4b0);
    local_c = 0;
    p = param_1;
    while ((iVar1 = local_c, param_1 + -(longlong)param_2 < p && (p[-1] != 0))) {
      piVar2 = par(p + -1,param_2 + (int)((longlong)p - (longlong)param_1 >> 2) + -1);
      p = piVar2 + 1;
      local_c = local_c + 1;
      local_4c8[local_c] =
           (int)((((longlong)p - (longlong)param_1 >> 2) + (longlong)param_2) / 0x14);
    }
    local_14 = local_c;
    local_10 = 0;
    for (p = param_1; param_1 + -(longlong)param_2 < p; p = p + -0x14) {
      if (*p < *param_1) {
        for (local_c = iVar1; -1 < local_c; local_c = local_c + -1) {
          if ((((longlong)p - (longlong)param_1 >> 2) + (longlong)param_2) / 0x14 ==
              (longlong)local_4c8[local_c]) {
            local_10 = 1;
            break;
          }
        }
      }
      if (local_10 == 1) {
        return p;
      }
    }
  }
  return p;
}



// asmt(int*, int, int, int, int)
