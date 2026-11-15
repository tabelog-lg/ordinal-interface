void limit(char *param_1)

{
  int iVar1;
  int iVar2;
  ostream *this;
  longlong local_6748 [300];
  int local_5de8 [6000];
  longlong *local_28;
  int local_20;
  int local_1c;
  undefined8 uStack_18;
  
  uStack_18 = 0x401abd;
  memset(local_5de8,0,24000);
  local_1c = 2;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 < local_1c) break;
    for (local_20 = 0; local_20 < local_1c + -1; local_20 = local_20 + 1) {
      local_5de8[(longlong)local_1c * 0x14 + (longlong)local_20] = local_1c;
    }
    local_1c = local_1c + 1;
  }
  for (local_1c = 0; local_1c < 300; local_1c = local_1c + 1) {
    local_6748[local_1c] = (longlong)(local_5de8 + (longlong)local_1c * 0x14);
  }
  local_28 = local_6748;
  iVar1 = atoi(param_1);
  if (iVar1 == 0) {
    this = std::operator<<((ostream *)&_ZSt4cout,"(0)");
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    iVar1 = atoi(param_1);
    iVar1 = max2(iVar1 + -1,1);
    iVar2 = atoi(param_1);
    maout((longlong)local_28,iVar2 + 1,iVar1);
  }
  return;
}



// type0(char*)
