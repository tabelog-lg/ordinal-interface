void arout(int *param_1)

{
  ostream *poVar1;
  int local_c;
  
  if (*param_1 == 0) {
    poVar1 = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(poVar1,std::endl<>);
  }
  else {
    for (local_c = 0; param_1[local_c] != 0; local_c = local_c + 1) {
      if ((param_1[(longlong)local_c + 1] == 0) || (param_1[local_c] < 1)) {
        if ((param_1[(longlong)local_c + 1] == 0) || (-1 < param_1[local_c])) {
          if (param_1[local_c] < 1) {
            poVar1 = std::operator<<((ostream *)&_ZSt4cout,'w');
            std::ostream::operator<<(poVar1,std::endl<>);
          }
          else {
            poVar1 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,param_1[local_c]);
            std::ostream::operator<<(poVar1,std::endl<>);
          }
        }
        else {
          poVar1 = std::operator<<((ostream *)&_ZSt4cout,'w');
          std::operator<<(poVar1,',');
        }
      }
      else {
        poVar1 = (ostream *)std::ostream::operator<<((ostream *)&_ZSt4cout,param_1[local_c]);
        std::operator<<(poVar1,',');
      }
    }
  }
  return;
}



// txar(char*)
