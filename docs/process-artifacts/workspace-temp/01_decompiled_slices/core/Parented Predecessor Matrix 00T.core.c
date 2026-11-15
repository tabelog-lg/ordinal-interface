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

int * txar(char *param_1)

{
  int iVar1;
  size_t sVar2;
  longlong lVar3;
  int *piVar4;
  double dVar5;
  int local_78 [21];
  int local_24;
  int local_20;
  int local_1c;
  
  piVar4 = local_78;
  for (lVar3 = 10; lVar3 != 0; lVar3 = lVar3 + -1) {
    piVar4[0] = 0;
    piVar4[1] = 0;
    piVar4 = piVar4 + 2;
  }
  sVar2 = strlen(param_1);
  local_24 = (int)sVar2;
  local_1c = 0;
  for (local_20 = 0; local_20 < local_24; local_20 = local_20 + (int)dVar5) {
    iVar1 = atoi(param_1 + local_20);
    local_78[local_1c] = iVar1;
    dVar5 = std::log10<int>(local_78[local_1c] * 100 + 1);
    local_1c = local_1c + 1;
  }
  return local_78;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// txma(char*)

longlong * txma(char *param_1)

{
  char *pcVar1;
  size_t sVar2;
  char local_8e98 [48];
  char local_8e68 [10000];
  int local_6758 [6000];
  longlong local_998 [302];
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  int *local_18;
  int local_10;
  int local_c;
  
  local_10 = 0x4016a9;
  local_c = 0;
  local_24 = 0;
  local_28 = 0;
  memset(local_6758,0,24000);
  local_8e98[0] = '\0';
  local_8e98[1] = '\0';
  local_8e98[2] = '\0';
  local_8e98[3] = '\0';
  local_8e98[4] = '\0';
  local_8e98[5] = '\0';
  local_8e98[6] = '\0';
  local_8e98[7] = '\0';
  local_8e98[8] = '\0';
  local_8e98[9] = '\0';
  local_8e98[10] = '\0';
  local_8e98[0xb] = '\0';
  local_8e98[0xc] = '\0';
  local_8e98[0xd] = '\0';
  local_8e98[0xe] = '\0';
  local_8e98[0xf] = '\0';
  local_8e98[0x10] = '\0';
  local_8e98[0x11] = '\0';
  local_8e98[0x12] = '\0';
  local_8e98[0x13] = '\0';
  local_8e98[0x14] = '\0';
  local_8e98[0x15] = '\0';
  local_8e98[0x16] = '\0';
  local_8e98[0x17] = '\0';
  local_8e98[0x18] = '\0';
  local_8e98[0x19] = '\0';
  local_8e98[0x1a] = '\0';
  local_8e98[0x1b] = '\0';
  local_8e98[0x1c] = '\0';
  local_8e98[0x1d] = '\0';
  local_8e98[0x1e] = '\0';
  local_8e98[0x1f] = '\0';
  local_8e98[0x20] = '\0';
  local_8e98[0x21] = '\0';
  local_8e98[0x22] = '\0';
  local_8e98[0x23] = '\0';
  local_8e98[0x24] = '\0';
  local_8e98[0x25] = '\0';
  local_8e98[0x26] = '\0';
  local_8e98[0x27] = '\0';
  strcpy(local_8e68,param_1);
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_20 = strchr(local_8e68,0x28);
    local_10 = 0;
    while( true ) {
      local_20 = local_20 + 1;
      pcVar1 = strchr(local_8e68,0x29);
      if (pcVar1 <= local_20) break;
      local_8e98[local_10] = *local_20;
      local_10 = local_10 + 1;
    }
    local_18 = txar(local_8e98);
    for (local_10 = 0; local_10 < 0x14; local_10 = local_10 + 1) {
      local_6758[(longlong)local_c * 0x14 + (longlong)local_10] = *local_18;
      local_18 = local_18 + 1;
    }
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
    if (x == 1) {
      sVar2 = strlen(local_8e98);
      y = (int)(sVar2 >> 1) + 1;
    }
    x = x + 1;
    for (local_10 = 0; local_10 < 0x28; local_10 = local_10 + 1) {
      local_8e98[local_10] = '\0';
    }
    pcVar1 = strchr(local_8e68,0x28);
    *pcVar1 = ',';
    pcVar1 = strchr(local_8e68,0x29);
    if (pcVar1[1] == '\0') break;
    pcVar1 = strchr(local_8e68,0x29);
    *pcVar1 = ',';
  }
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_998[local_c] = (longlong)(local_6758 + (longlong)local_c * 0x14);
  }
  return local_998;
}



// maout(int**, int, int)

void maout(longlong param_1,int param_2,int param_3)

{
  int local_c;
  
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    arout(*(longlong *)(param_1 + (longlong)local_c * 8),param_3);
  }
  std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  return;
}



// comp(int*, int*)

undefined8 comp(longlong param_1,longlong param_2)

{
  undefined8 uVar1;
  undefined4 local_c;
  
  local_c = 0;
  while ((local_c < 300 &&
         (*(int *)(param_1 + (longlong)local_c * 4) == *(int *)(param_2 + (longlong)local_c * 4))))
  {
    local_c = local_c + 1;
  }
  if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4)) {
    uVar1 = 0xffffffff;
  }
  else if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}



// max2(int, int)

int max2(int param_1,int param_2)

{
  if (param_1 < param_2) {
    param_1 = param_2;
  }
  return param_1;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// limit(char*)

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
    for (local_c = 0; local_c < y; local_c = local_c + 1) {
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

void precursor(char *param_1)

{
  longlong *plVar1;
  ostream *this;
  
  plVar1 = txma(param_1);
  if (x == 1) {
    this = std::operator<<((ostream *)&_ZSt4cout,'0');
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    maout((longlong)plVar1,x + -1,y);
  }
  return;
}



// expand(char*, char*)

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
    maout((longlong)plVar2,x + -1,y);
  }
  else {
    Ex(local_28,iVar1);
    for (local_c = 0; local_c < x; local_c = local_c + 1) {
      std::operator<<((ostream *)&_ZSt4cout,'(');
      for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
        if (local_10 == y + -1) {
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

void compare0(char *param_1,char *param_2)

{
  bool bVar1;
  int iVar2;
  size_t sVar3;
  ostream *poVar4;
  undefined8 uVar5;
  undefined4 local_5de8 [6000];
  int local_28;
  int local_24;
  longlong *local_20;
  int local_18;
  int local_14;
  undefined4 *local_10;
  
  local_10 = (undefined4 *)0x401f97;
  sVar3 = strlen(param_2);
  if (sVar3 < 3) {
    poVar4 = std::operator<<((ostream *)&_ZSt4cout,'1');
    std::ostream::operator<<(poVar4,std::endl<>);
  }
  else {
    sVar3 = strlen(param_1);
    if (2 < sVar3) {
      memset(local_5de8,0,24000);
      local_20 = txma(param_1);
      for (local_14 = 0; local_14 < 300; local_14 = local_14 + 1) {
        for (local_18 = 0; local_18 < 0x14; local_18 = local_18 + 1) {
          local_5de8[(longlong)local_14 * 0x14 + (longlong)local_18] =
               *(undefined4 *)((longlong)local_18 * 4 + local_20[local_14]);
        }
      }
      local_24 = x;
      x = 0;
      local_20 = txma(param_2);
      local_14 = 0;
      local_10 = local_5de8;
      while( true ) {
        uVar5 = comp(local_20[local_14],(longlong)local_10);
        if (((int)uVar5 == 0) && (iVar2 = max2(x,local_24), local_14 < iVar2)) {
          bVar1 = true;
        }
        else {
          bVar1 = false;
        }
        if (!bVar1) break;
        local_14 = local_14 + 1;
        local_10 = local_5de8 + (longlong)local_14 * 0x14;
      }
      uVar5 = comp(local_20[local_14],(longlong)local_10);
      local_28 = (int)uVar5;
      if ((local_28 != -1) && ((local_28 != 0 || (local_24 < x)))) {
        poVar4 = std::operator<<((ostream *)&_ZSt4cout,'2');
        std::ostream::operator<<(poVar4,std::endl<>);
        return;
      }
      poVar4 = std::operator<<((ostream *)&_ZSt4cout,'1');
      std::ostream::operator<<(poVar4,std::endl<>);
      return;
    }
    poVar4 = std::operator<<((ostream *)&_ZSt4cout,'2');
    std::ostream::operator<<(poVar4,std::endl<>);
  }
  return;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe

int __cdecl main(int _Argc,char **_Argv,char **_Env)

{
  undefined1 *puVar1;
  char *pcVar2;
  char *pcVar3;
  string local_27c8 [32];
  string local_27a8 [32];
  string local_2788 [32];
  string local_2768 [32];
  string local_2748 [32];
  undefined1 local_2728 [10000];
  undefined8 uStack_18;
  
  uStack_18 = 0x402258;
  __main();
  puts("Ordinal Notation Protocol 2");
  name0();
  do {
    x = 0;
    y = 0;
    memset(local_2728,0,10000);
    std::__cxx11::string::string(local_27c8);
    std::__cxx11::string::string(local_27a8);
    std::__cxx11::string::string(local_2788);
    std::__cxx11::string::string(local_2768);
    std::__cxx11::string::string(local_2748);
    std::getline<>((istream *)&_ZSt3cin,local_27c8);
    puVar1 = (undefined1 *)std::__cxx11::string::operator[]((ulonglong)local_27c8);
    switch(*puVar1) {
    case 0x31:
      std::getline<>((istream *)&_ZSt3cin,local_27a8);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      limit(pcVar2);
      break;
    case 0x32:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      type0(pcVar2);
      break;
    case 0x33:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      precursor(pcVar2);
      break;
    case 0x34:
      std::getline<>((istream *)&_ZSt3cin,local_27a8);
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      expand(pcVar3,pcVar2);
      break;
    case 0x35:
      std::getline<>((istream *)&_ZSt3cin,local_2788);
      std::getline<>((istream *)&_ZSt3cin,local_2768);
      pcVar2 = (char *)std::__cxx11::string::c_str();
      pcVar3 = (char *)std::__cxx11::string::c_str();
      compare0(pcVar3,pcVar2);
    }
    std::__cxx11::string::~string(local_2748);
    std::__cxx11::string::~string(local_2768);
    std::__cxx11::string::~string(local_2788);
    std::__cxx11::string::~string(local_27a8);
    std::__cxx11::string::~string(local_27c8);
  } while( true );
}



// name0()

void name0(void)

{
  puts("Parented Predecessor Matrix 00T");
  return;
}



// WARNING: Removing unreachable block (ram,0x004027ad)
// WARNING: Removing unreachable block (ram,0x004027b7)
// WARNING: Removing unreachable block (ram,0x00402819)
// WARNING: Removing unreachable block (ram,0x004027bd)
// WARNING: Removing unreachable block (ram,0x00402641)
// WARNING: Removing unreachable block (ram,0x0040264b)
// WARNING: Removing unreachable block (ram,0x0040286f)
// WARNING: Removing unreachable block (ram,0x004028ce)
// WARNING: Removing unreachable block (ram,0x00402875)
// WARNING: Removing unreachable block (ram,0x0040291f)
// WARNING: Removing unreachable block (ram,0x00402928)
// WARNING: Removing unreachable block (ram,0x00402956)
// WARNING: Removing unreachable block (ram,0x00402b4b)
// Ex(int (*) [20], int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  int iVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *puVar6;
  undefined8 local_88 [12];
  int local_24;
  int local_20;
  int local_1c;
  
  puVar6 = local_88;
  for (lVar5 = 10; lVar5 != 0; lVar5 = lVar5 + -1) {
    *puVar6 = 0;
    puVar6 = puVar6 + 1;
  }
  bVar2 = true;
  for (local_20 = 0; local_20 < x; local_20 = local_20 + 1) {
    for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
      *(undefined4 *)(&ac + ((longlong)local_20 * 0x14 + (longlong)local_24) * 4) =
           *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4);
    }
  }
  local_1c = 0;
  while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) != 0) {
    local_1c = local_1c + 1;
  }
  iVar1 = local_1c + -1;
  iVar3 = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) + -1;
  iVar4 = (x + -1) - iVar3;
  if (iVar1 < 1) {
    for (local_24 = x + -2; iVar3 < local_24; local_24 = local_24 + -1) {
      if (*(int *)((longlong)local_24 * 0x50 + param_1 + (longlong)iVar1 * 4) ==
          *(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4)) {
        bVar2 = false;
      }
    }
  }
  else {
    for (local_20 = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_1c + -2) * 4);
        local_20 = local_20 + -1, iVar3 < local_20;
        local_20 = *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)(local_1c + -2) * 4)) {
      if (*(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)iVar1 * 4) ==
          *(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4)) {
        bVar2 = false;
      }
    }
  }
  if (bVar2) {
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) + -1;
  }
  else {
    *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4) =
         *(undefined4 *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4);
  }
  local_24 = local_1c;
  while (*(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)local_24 * 4) != 0) {
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_24 * 4) =
         (*(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)local_24 * 4) +
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)iVar1 * 4)) -
         *(int *)((longlong)iVar3 * 0x50 + param_1 + (longlong)iVar1 * 4);
    local_24 = local_24 + 1;
  }
  for (local_20 = x; local_20 <= param_2 * iVar4 + x; local_20 = local_20 + 1) {
    if (((local_20 - iVar3) / iVar4) * iVar4 == local_20 - iVar3) {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (local_24 < iVar1) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4) +
               iVar4;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
    else {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (iVar3 < *(int *)((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4)
           ) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4) +
               iVar4;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - iVar4) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
  }
  x = param_2 * iVar4 + x + -1;
  if ((*(int *)(((longlong)y + 1) * 0x50 + param_1 + (longlong)(y + -1) * 4) == 0) && (y != 1)) {
    y = y + -1;
  }
  return;
}


