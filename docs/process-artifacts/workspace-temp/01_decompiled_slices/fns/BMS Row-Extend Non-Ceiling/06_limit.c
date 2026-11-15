void limit(char *param_1)

{
  int iVar1;
  ostream *this;
  longlong local_c4f8 [300];
  undefined4 local_bb98 [12000];
  longlong *local_18;
  undefined4 uStack_10;
  int local_c;
  
  uStack_10 = 0x401ad4;
  local_c = 0;
  memset(local_bb98,0,48000);
  local_c = 0;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 <= local_c) break;
    local_bb98[(longlong)local_c + 0x28] = 1;
    local_c = local_c + 1;
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_c4f8[local_c] = (longlong)(local_bb98 + (longlong)local_c * 0x28);
  }
  local_18 = local_c4f8;
  iVar1 = atoi(param_1);
  if (iVar1 == 0) {
    this = std::operator<<((ostream *)&_ZSt4cout,"(0)(0)");
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    atoi(param_1);
    maout((longlong)local_18,2);
  }
  return;
}



// type0(char*)
