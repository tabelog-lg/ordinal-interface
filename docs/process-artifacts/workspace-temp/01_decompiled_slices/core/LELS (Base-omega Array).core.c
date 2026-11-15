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
  for (local_20 = 0; local_20 < local_24; local_20 = local_20 + iVar1) {
    iVar1 = atoi(param_1 + local_20);
    local_78[local_1c] = iVar1;
    dVar5 = std::log10<int>(local_78[local_1c] * 100 + 1);
    iVar1 = max2((int)dVar5,2);
    local_1c = local_1c + 1;
  }
  return local_78;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// txma(char*)

longlong * txma(char *param_1)

{
  char *pcVar1;
  char local_8e98 [48];
  char local_8e68 [10000];
  int local_6758 [21];
  int aiStack_6704 [5979];
  longlong local_998 [302];
  undefined4 local_28;
  undefined4 local_24;
  char *local_20;
  int *local_18;
  int local_10;
  int local_c;
  
  local_10 = 0x4016d3;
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
      y = 0x13;
      while ((0 < y && (local_6758[(longlong)y + 0x14] == 0))) {
        y = y + -1;
      }
      y = y + 2;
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



// compa(int*, int*)

undefined8 compa(longlong param_1,longlong param_2)

{
  int local_c;
  
  local_c = y;
  while( true ) {
    local_c = local_c + -1;
    if (local_c < 0) {
      return 0;
    }
    if (*(int *)(param_1 + (longlong)local_c * 4) < *(int *)(param_2 + (longlong)local_c * 4))
    break;
    if (*(int *)(param_2 + (longlong)local_c * 4) < *(int *)(param_1 + (longlong)local_c * 4)) {
      return 1;
    }
  }
  return 0xffffffff;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// limit(char*)

void limit(char *param_1)

{
  int iVar1;
  ostream *this;
  longlong local_6738 [300];
  undefined4 local_5dd8 [6000];
  longlong *local_18;
  undefined4 uStack_10;
  int local_c;
  
  uStack_10 = 0x401acd;
  local_c = 0;
  memset(local_5dd8,0,24000);
  iVar1 = atoi(param_1);
  local_5dd8[(longlong)(iVar1 + -1) + 0x14] = 1;
  for (local_c = 0; local_c < 300; local_c = local_c + 1) {
    local_6738[local_c] = (longlong)(local_5dd8 + (longlong)local_c * 0x14);
  }
  local_18 = local_6738;
  iVar1 = atoi(param_1);
  if (iVar1 == 0) {
    this = std::operator<<((ostream *)&_ZSt4cout,"(0)");
    std::ostream::operator<<(this,std::endl<>);
  }
  else {
    iVar1 = atoi(param_1);
    maout((longlong)local_18,2,iVar1);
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
    maout((longlong)plVar1,x + -1,y + -1);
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
  
  local_10 = (undefined4 *)0x401f36;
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
        uVar5 = compa(local_20[local_14],(longlong)local_10);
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
      uVar5 = compa(local_20[local_14],(longlong)local_10);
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
  
  uStack_18 = 0x4021f7;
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
  puts("Linear Eternally Lifting Sequence");
  return;
}



// par1(int*)

longlong par1(longlong param_1)

{
  undefined8 uVar1;
  longlong local_18;
  int local_10;
  int local_c;
  
  local_c = 0;
  for (local_10 = 0; local_10 < y; local_10 = local_10 + 1) {
    local_c = local_c + *(int *)(param_1 + (longlong)local_10 * 4);
  }
  local_18 = param_1;
  if (local_c != 0) {
    while (uVar1 = compa(local_18,param_1), -1 < (char)((ulonglong)uVar1 >> 0x18)) {
      local_18 = local_18 + -0x50;
    }
  }
  return local_18;
}



// WARNING: Function: ___chkstk_ms replaced with injection: alloca_probe
// Ex(int (*) [20], int)

void Ex(longlong param_1,int param_2)

{
  int iVar1;
  bool bVar2;
  undefined8 uVar3;
  longlong lVar4;
  undefined8 *puVar5;
  undefined8 local_5ed8;
  undefined8 local_5e88 [10];
  int local_5e38 [6000];
  int local_78;
  int local_74;
  undefined8 *local_70;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  longlong local_20;
  
  local_20 = 0x40252f;
  memset(local_5e38,0,24000);
  puVar5 = local_5e88;
  for (lVar4 = 10; lVar4 != 0; lVar4 = lVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  local_24 = 0;
  for (local_28 = 0; iVar1 = y, local_28 < x; local_28 = local_28 + 1) {
    do {
      local_2c = iVar1 + -1;
      if (local_2c < 0) goto LAB_00402762;
      if (*(int *)((longlong)local_28 * 0x50 + param_1 + (longlong)local_2c * 4) == 0) {
        local_5e38[(longlong)local_28 * 0x14 + (longlong)local_2c] = 0;
      }
      else {
        iVar1 = *(int *)((longlong)local_28 * 0x50 + param_1 + (longlong)local_2c * 4);
        lVar4 = par1(param_1 + (longlong)local_28 * 0x50);
        local_5e38[(longlong)local_28 * 0x14 + (longlong)local_2c] =
             iVar1 - *(int *)((longlong)local_2c * 4 + lVar4);
      }
      iVar1 = local_2c;
    } while (local_5e38[(longlong)local_28 * 0x14 + (longlong)local_2c] == 0);
    while (local_30 = iVar1 + -1, -1 < local_30) {
      local_5e38[(longlong)local_28 * 0x14 + (longlong)local_30] =
           *(int *)((longlong)local_28 * 0x50 + param_1 + (longlong)local_30 * 4);
      iVar1 = local_30;
    }
LAB_00402762:
  }
  puVar5 = &local_5ed8;
  for (lVar4 = 10; lVar4 != 0; lVar4 = lVar4 + -1) {
    *puVar5 = 0;
    puVar5 = puVar5 + 1;
  }
  local_5ed8._4_4_ = 1;
  local_70 = &local_5ed8;
  if ((local_5e38[(longlong)(x + -1) * 0x14] == 1) &&
     ((uVar3 = compa((longlong)local_70,(longlong)(local_5e38 + (longlong)(x + -1) * 0x14)),
      (int)uVar3 == 1 || (y == 1)))) {
    bVar2 = true;
  }
  else {
    bVar2 = false;
  }
  if (bVar2) {
    local_20 = par1(param_1 + (longlong)x * 0x50 + -0x50);
  }
  else {
    local_20 = param_1 + (longlong)x * 0x50 + -0x50;
    while ((uVar3 = compa((longlong)(local_5e38 + (longlong)(x + -1) * 0x14),
                          (longlong)(local_5e38 + ((local_20 - param_1 >> 2) / 0x14) * 0x14)),
           (int)uVar3 < 1 && (lVar4 = par1(local_20), local_20 != lVar4))) {
      local_20 = par1(local_20);
    }
  }
  local_74 = (int)(((param_1 + (longlong)x * 0x50 + -0x50) - local_20 >> 2) / 0x14);
  local_34 = y;
  while (local_34 = local_34 + -1, -1 < local_34) {
    local_24 = local_24 + *(int *)(param_1 + 0x50 + (longlong)local_34 * 4);
  }
  if (((local_24 == 1) && (x == 2)) && (2 < y)) {
    y = y + -1;
  }
  local_3c = 0;
  local_40 = -1;
  local_78 = param_2;
  if (*(int *)(param_1 + (longlong)x * 0x50 + -0x50) == 0) {
    local_3c = 0;
    while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_3c * 4) == 0) {
      local_3c = local_3c + 1;
    }
    lVar4 = par1(param_1 + (longlong)x * 0x50 + -0x50);
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_3c + -1) * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)(local_3c + -1) * 4) +
         *(int *)((longlong)local_3c * 4 + -4 + lVar4) + param_2;
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_3c * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_3c * 4) + -1;
    local_3c = 0;
    while (local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_3c] == 0) {
      local_3c = local_3c + 1;
    }
    local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_3c] =
         local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_3c] + -1;
    local_5e38[(longlong)(x + -1) * 0x14 + (longlong)(local_3c + -1)] = param_2;
    local_38 = 1;
  }
  else {
    local_5e38[(longlong)(x + -1) * 0x14] = local_5e38[(longlong)(x + -1) * 0x14] + -1;
    local_44 = 0;
    while (*(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_44 * 4) == 0) {
      local_44 = local_44 + 1;
    }
    *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_44 * 4) =
         *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_44 * 4) + -1;
    local_38 = param_2;
  }
  local_48 = x;
  do {
    if (local_38 * local_74 + x < local_48) {
      x = local_38 * local_74 + x + -1;
      return;
    }
    local_4c = -1;
    local_50 = -1;
    local_54 = 0;
    local_58 = -1;
    local_5c = -1;
    local_60 = y;
    do {
      local_60 = local_60 + -1;
      local_64 = y;
      if (local_60 < 0) goto LAB_00402fab;
      if ((local_40 == -1) && (local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_60] != 0)) {
        local_40 = local_60;
      }
      if ((local_58 == -1) &&
         (local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_60] != 0)) {
        local_58 = local_60;
      }
      if ((local_58 != -1) && (local_3c + -1 <= local_58)) {
        local_54 = local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_60] /
                   (local_5e38[(longlong)((x + -1) - local_74) * 0x14 + (longlong)local_60] + 1);
      }
      if ((local_5c == -1) &&
         (*(int *)((longlong)(local_48 - local_74) * 0x50 + param_1 + (longlong)local_60 * 4) != 0))
      {
        local_5c = local_60;
      }
    } while ((local_40 < local_5c) || (local_5c < 0));
    local_54 = 0;
LAB_00402fab:
    while (local_64 = local_64 + -1, -1 < local_64) {
      if ((local_54 < 1) || (local_74 + x + -1 <= local_48)) {
        local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] =
             local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_64];
      }
      else {
        if (local_64 < local_4c) {
          local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] =
               local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_64] * local_54;
        }
        else {
          local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] =
               local_5e38[(longlong)(local_48 - local_74) * 0x14 + (longlong)local_64] +
               local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_64] * local_54;
        }
        if ((local_5e38[(longlong)(x + -1) * 0x14 + (longlong)local_64] != 0) && (local_4c == -1)) {
          local_4c = local_64;
        }
      }
      if (local_64 < local_50) {
        *(int *)((longlong)local_48 * 0x50 + param_1 + (longlong)local_64 * 4) =
             local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64];
      }
      else {
        lVar4 = par1(param_1 + (longlong)(local_48 - local_74) * 0x50);
        *(int *)((longlong)local_48 * 0x50 + param_1 + (longlong)local_64 * 4) =
             local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] +
             *(int *)(((longlong)local_64 + (longlong)(local_74 * 0x14)) * 4 + lVar4);
      }
      if ((local_5e38[(longlong)local_48 * 0x14 + (longlong)local_64] != 0) && (local_50 == -1)) {
        local_50 = local_64;
      }
    }
    local_48 = local_48 + 1;
  } while( true );
}


