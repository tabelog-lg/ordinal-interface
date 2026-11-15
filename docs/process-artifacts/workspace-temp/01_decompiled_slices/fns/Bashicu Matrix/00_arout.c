void arout(longlong param_1,int param_2)

{
  ostream *poVar1;
  int local_c;
  
  std::operator<<((ostream *)&_ZSt4cout,'(');
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    if (local_c == param_2 + -1) {
      poVar1 = (ostream *)
               std::ostream::operator<<
                         ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
      std::operator<<(poVar1,')');
    }
    else {
      poVar1 = (ostream *)
               std::ostream::operator<<
                         ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
      std::operator<<(poVar1,',');
    }
  }
  return;
}



// txar(char*)
