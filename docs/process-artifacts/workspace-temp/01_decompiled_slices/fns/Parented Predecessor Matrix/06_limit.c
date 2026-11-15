void limit(char *param_1)

{
  int iVar1;
  ostream *this;
  longlong local_6738 [300];
  undefined4 local_5dd8 [6000];
  longlong *local_18;
  undefined4 uStack_10;
  int local_c;
  
  uStack_10 = 0x401abc;
  local_c = 0;
  memset(local_5dd8,0,24000);
  local_c = 0;
  while( true ) {
    iVar1 = atoi(param_1);
    if (iVar1 <= local_c) break;
    local_5dd8[(longlong)local_c + 0x14] = 1;
    local_c = local_c + 1;
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_6738[local_c] = (longlong)(local_5dd8 + (longlong)local_c * 0x14);
  }
  local_18 = local_6738;
  iVar1 = atoi(param_1);
  if (iVar1 == 0) {
    this = std::operator<<((ostream *)&_ZSt4cout,"(0)(0)");
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    iVar1 = atoi(param_1);
    maout((longlong)local_18,2,iVar1);
  }
  return;
}



// type0(char*)
