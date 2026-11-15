void maout(longlong param_1,int param_2)

{
  int local_c;
  
  for (local_c = 0; local_c < param_2; local_c = local_c + 1) {
    arout(*(longlong *)(param_1 + (longlong)local_c * 8));
  }
  std::ostream::operator<<((ostream *)&_ZSt4cout,std::endl<>);
  return;
}



// comp(int*, int*)
