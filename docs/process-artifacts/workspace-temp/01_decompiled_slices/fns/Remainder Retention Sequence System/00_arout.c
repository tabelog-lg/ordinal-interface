void arout(longlong param_1)

{
  ostream *poVar1;
  int local_c;
  
  if (*(int *)(param_1 + 4) == 0) {
    poVar1 = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(poVar1,std::endl<>);
  }
  else {
    local_c = 1;
    while (*(int *)(param_1 + (longlong)local_c * 4) != 0) {
      if (*(int *)(param_1 + ((longlong)local_c + 1) * 4) == 0) {
        poVar1 = (ostream *)
                 std::ostream::operator<<
                           ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
        std::ostream::operator<<(poVar1,std::endl<>);
      }
      else {
        poVar1 = (ostream *)
                 std::ostream::operator<<
                           ((ostream *)&_ZSt4cout,*(int *)(param_1 + (longlong)local_c * 4));
        std::operator<<(poVar1,' ');
      }
      local_c = local_c + 1;
    }
  }
  return;
}



// txar(char*)
