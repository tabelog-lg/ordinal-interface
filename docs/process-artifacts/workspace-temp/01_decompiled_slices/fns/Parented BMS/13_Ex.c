void Ex(longlong param_1,int param_2)

{
  int iVar1;
  int iVar2;
  longlong lVar3;
  undefined8 *puVar4;
  undefined8 local_88 [12];
  int local_24;
  int local_20;
  int local_1c;
  
  puVar4 = local_88;
  for (lVar3 = 10; lVar3 != 0; lVar3 = lVar3 + -1) {
    *puVar4 = 0;
    puVar4 = puVar4 + 1;
  }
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
  local_1c = local_1c + -1;
  iVar1 = *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4) + -1;
  iVar2 = (x + -1) - iVar1;
  local_24 = local_1c;
  if ((x == 2) && (y != 1)) {
    y = y + -1;
  }
  for (; local_24 < y; local_24 = local_24 + 1) {
    *(undefined4 *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_24 * 4) =
         *(undefined4 *)((longlong)iVar1 * 0x50 + param_1 + (longlong)local_24 * 4);
  }
  for (local_20 = x; local_20 <= param_2 * iVar2 + x; local_20 = local_20 + 1) {
    if (((local_20 - iVar1) / iVar2) * iVar2 == local_20 - iVar1) {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (local_24 < local_1c) {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - iVar2) * 0x50 + param_1 + (longlong)local_24 * 4) +
               iVar2;
        }
        else {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - iVar2) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
      }
    }
    else {
      for (local_24 = 0; local_24 < y; local_24 = local_24 + 1) {
        if (*(int *)((longlong)(local_20 - iVar2) * 0x50 + param_1 + (longlong)local_24 * 4) <
            *(int *)((longlong)x * 0x50 + -0x50 + param_1 + (longlong)local_1c * 4)) {
          *(undefined4 *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(undefined4 *)
                ((longlong)(local_20 - iVar2) * 0x50 + param_1 + (longlong)local_24 * 4);
        }
        else {
          *(int *)((longlong)local_20 * 0x50 + param_1 + (longlong)local_24 * 4) =
               *(int *)((longlong)(local_20 - iVar2) * 0x50 + param_1 + (longlong)local_24 * 4) +
               iVar2;
        }
      }
    }
  }
  x = param_2 * iVar2 + x + -1;
  return;
}
