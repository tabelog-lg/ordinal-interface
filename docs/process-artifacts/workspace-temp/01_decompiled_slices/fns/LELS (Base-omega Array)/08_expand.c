void expand(char *param_1,char *param_2)

{
  int iVar1;
  longlong *plVar2;
  ostream *poVar3;
  longlong local_28;
  int local_10;
  int local_c;
  
  iVar1 = atoi(param_1);
  plVar2 = txma(param_2);
  for (local_c = 0; local_c < x; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
      *(undefined4 *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28) =
           *(undefined4 *)(plVar2[local_c] + (longlong)local_10 * 4);
    }
  }
  if (iVar1 == 0) {
    maout((longlong)plVar2,x + -1,y + -1);
  }
  else {
    Ex(local_28,iVar1);
    for (local_c = 0; local_c < x; local_c = local_c + 1) {
      std::operator<<((ostream *)&_ZSt4cout,'(');
      for (local_10 = 0; local_10 < y + -1; local_10 = local_10 + 1) {
        if (local_10 == y + -2) {
          poVar3 = (ostream *)
                   std::ostream::operator<<
                             ((ostream *)&_ZSt4cout,
                              *(int *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28)
                             );
          std::operator<<(poVar3,')');
        }
        else {
          poVar3 = (ostream *)
                   std::ostream::operator<<
                             ((ostream *)&_ZSt4cout,
                              *(int *)((longlong)local_10 * 4 + (longlong)local_c * 0x50 + local_28)
                             );
          std::operator<<(poVar3,',');
        }
      }
    }
    std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// compare0(char*, char*)
