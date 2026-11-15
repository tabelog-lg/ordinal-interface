void type0(char *param_1)

{
  bool bVar1;
  size_t sVar2;
  ostream *poVar3;
  longlong *plVar4;
  int local_c;
  
  sVar2 = strlen(param_1);
  if (sVar2 < 3) {
    poVar3 = std::operator<<((ostream *)&_ZSt4cout,'1');
    std::ostream::operator<<(poVar3,std::endl<>);
  }
  else {
    bVar1 = true;
    plVar4 = txma(param_1);
    for (local_c = 0; local_c < 0x28; local_c = local_c + 1) {
      if (*(int *)((longlong)local_c * 4 + plVar4[(longlong)x + -1]) != 0) {
        bVar1 = false;
      }
    }
    if (bVar1) {
      poVar3 = std::operator<<((ostream *)&_ZSt4cout,'2');
      std::ostream::operator<<(poVar3,std::endl<>);
    }
    else {
      poVar3 = std::operator<<((ostream *)&_ZSt4cout,'3');
      std::ostream::operator<<(poVar3,std::endl<>);
    }
  }
  return;
}



// precursor(char*)
