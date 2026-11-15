void dlt(longlong param_1,int param_2)

{
  undefined4 local_c;
  
  for (local_c = param_2; local_c < 500; local_c = local_c + 1) {
    *(undefined4 *)(param_1 + (longlong)local_c * 4) =
         *(undefined4 *)(((longlong)local_c + 1) * 4 + param_1);
  }
  return;
}



// po(int*, int)
