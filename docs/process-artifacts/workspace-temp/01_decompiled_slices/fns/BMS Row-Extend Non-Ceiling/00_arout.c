void arout(longlong param_1)

{
  ostream *poVar1;
  int local_c;
  
  std::operator<<((ostream *)&_ZSt4cout,'(');
  local_c = 0;
  while ((local_c == 0 || (*(int *)(param_1 + (longlong)local_c * 4) != 0))) {
    if (*(int *)(param_1 + ((longlong)local_c + 1) * 4) == 0) {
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
    local_c = local_c + 1;
  }
  return;
}



// txar(char*)
