/**
 * Parented Predecessor Matrix 2 —— precpr 版（第三批 exe.c，2026-11-15）
 *
 * 与 ppm.ts 唯一差别在 descendOrFall()：旧版「父链上出现同值就回落到父值」，
 * 本版要求同值 **且** precpr / precpr2 的比较结果 != 1 才回落。
 * 第三批的 exe.c 里为此新增了 precpr(int*,int*,int) 与 precpr2(int*,int*,int)
 * 两个函数（旧版 PPM 里没有）。
 *
 * c0 < 1 用 precpr（逐行比较 m[pr+k][c0] 与 m[r+k][c0]）；
 * c0 >= 1 用 precpr2（沿 c0-1 列的父链上溯后再比较）。
 *
 * ★ 注意：precpr2 的 Ghidra 输出含未初始化局部变量 local_14、
 *   栈数组 local_4d8[] 的索引可能越界，属于不可靠区域；这里按语义直译，
 *   没有源 exe 可跑，未能逐字节验证。详见 docs/pps-precpr-batch/。
 */
import { Ppm } from './ppm';

export class Ppm2Precpr extends Ppm {
  override readonly name = 'Parented Predecessor Matrix 2 (precpr)';

  /** 比较 m[pr+k][c0] 与 m[r+k][c0]（k=0..L）的字典序，同 ppsPrecpr */
  private matPrecpr(pr: number, r: number, c0: number, L: number): number {
    for (let k = 0; ; k++) {
      if (L < k) return 0;
      const A = this.at(pr + k, c0), B = this.at(r + k, c0);
      if (A < B) return 2;
      if (B < A) return 1;
    }
  }

  /**
   * 沿 c0-1 列的父链上溯收集行号，再从链尾与 marker 位置往回比较
   * m[chain[k]-1][c0]。语义直译，见文件头说明。
   */
  private matPrecpr2(pr: number, r: number, c0: number, L: number): number {
    const chain = new Array<number>(303).fill(0);
    let row = pr + L; // &m[x-1][c0-1] 的行号（pr + L == x - 1）
    let k = 0, marker = -1;
    for (;;) {
      if (row < pr - 1) {
        k--;
        for (let t = 0; ; t++) {
          if (k < t) return 0;
          const A = k - t >= 0 && k - t < 303 ? this.at(chain[k - t] - 1, c0) : 0;
          const B = marker >= 0 && marker - t >= 0 && marker - t < 303
            ? this.at(chain[marker - t] - 1, c0) : 0;
          if (A < B) return 2;
          if (marker - t < 0 || B < A) return 1;
        }
      }
      if (k < 303) chain[k] = row;
      if (row === r) marker = k;
      const v = this.at(row, c0 - 1);
      if (v === 0 && row !== pr) return 0;
      row = v - 1;
      k++;
      if (k >= 303) return 0;
    }
  }

  protected override descendOrFall(nc: number, c0: number, pr: number): void {
    const L = this.x - 1 - pr;
    let descend = true;
    if (c0 < 1) {
      for (let r = this.x - 2; pr < r; r--)
        if (this.at(r, c0) === this.at(pr, c0) &&
            this.matPrecpr(pr, r, c0, L) !== 1) descend = false;
    } else {
      let r = this.at(this.x - 1, nc - 2);
      for (;;) {
        r = r - 1;
        if (!(pr < r)) break;
        if (this.at(r, c0) === this.at(pr, c0) &&
            this.matPrecpr2(pr, r, c0, L) !== 1) descend = false;
        r = this.at(r, nc - 2);
      }
    }
    if (descend) this.put(this.x - 1, c0, this.at(this.x - 1, c0) - 1);
    else this.put(this.x - 1, c0, this.at(pr, c0));
  }
}

export const ppm2Precpr = new Ppm2Precpr();
export default ppm2Precpr;
