// b2 独立再計算 (Rust). 使い方: chk <n> <出力ファイル> <平面ファイル...>
// 平面ファイル: 空白区切りの整数。n+1 個ずつが1直線の点番号。
use std::arch::x86_64::*;
use std::io::Write;
use std::collections::HashMap;

struct Plane { n: usize, v: usize, lp: Vec<u16>, join: Vec<u16>, meet: Vec<u16>, inc: Vec<bool> }
impl Plane {
    fn load(path: &str, n: usize) -> Result<Plane, String> {
        let t = std::fs::read_to_string(path).map_err(|e| e.to_string())?;
        let v = n*n+n+1; let k = n+1;
        let mut lp = Vec::new();
        for w in t.split_ascii_whitespace() { lp.push(w.parse::<u16>().map_err(|e| format!("{e} {w}"))?); }
        if lp.len() != v*k { return Err(format!("len {}", lp.len())); }
        if lp.iter().any(|&x| x as usize >= v) { return Err("range".into()); }
        let none = 65535u16;
        let mut join = vec![none; v*v]; let mut meet = vec![none; v*v]; let mut inc = vec![false; v*v];
        let mut pl = vec![Vec::new(); v];
        for l in 0..v { for i in 0..k { let p = lp[l*k+i] as usize; pl[p].push(l); inc[l*v+p] = true;
            for j in 0..k { if i != j { let q = lp[l*k+j] as usize;
                if join[p*v+q] != none { return Err("join twice".into()); }
                join[p*v+q] = l as u16; } } } }
        for p in 0..v { if pl[p].len() != k { return Err("deg".into()); }
            for &a in &pl[p] { for &b in &pl[p] { if a != b {
                if meet[a*v+b] != none { return Err("meet twice".into()); }
                meet[a*v+b] = p as u16; } } } }
        // v*v 対が全部1回ずつ埋まったこと
        for a in 0..v { for b in 0..v { if a != b && (join[a*v+b] == none || meet[a*v+b] == none) { return Err("missing".into()); } } }
        Ok(Plane { n, v, lp, join, meet, inc })
    }
    fn j(&self, p: usize, q: usize) -> usize { self.join[p*self.v+q] as usize }
    fn m(&self, a: usize, b: usize) -> usize { self.meet[a*self.v+b] as usize }
    fn pts(&self, l: usize) -> Vec<usize> { let k = self.n+1; self.lp[l*k..l*k+k].iter().map(|&x| x as usize).collect() }

    // 中心 c・軸 a (c は a 上) の elation で p -> p2 となるものがあるか。全点の写像を作り、全直線の像が直線か確かめる。
    fn elation(&self, c: usize, a: usize, p: usize, p2: usize) -> bool {
        let v = self.v; let mut f: Vec<usize> = (0..v).collect();
        let cp = self.j(c, p);
        f[p] = p2;
        let image = |q: usize, b: usize, b2: usize| -> usize {
            let r = self.m(a, self.j(b, q)); self.m(self.j(c, q), self.j(b2, r)) };
        let mut q0 = usize::MAX;
        for q in 0..v { if !self.inc[a*v+q] && !self.inc[cp*v+q] { f[q] = image(q, p, p2); if q0 == usize::MAX { q0 = q; } } }
        for q in 0..v { if q != p && self.inc[cp*v+q] && !self.inc[a*v+q] { f[q] = image(q, q0, f[q0]); } }
        let k = self.n+1;
        for l in 0..v { let s = &self.lp[l*k..l*k+k];
            let (x, y) = (f[s[0] as usize], f[s[1] as usize]);
            if x == y { return false; }
            let m = self.j(x, y);
            if s.iter().any(|&z| !self.inc[m*v+f[z as usize]]) { return false; } }
        true
    }
    // (c,a) の elation の個数 (恒等を除く)
    fn nel(&self, c: usize, a: usize, memo: &mut HashMap<(usize,usize),usize>) -> usize {
        if let Some(&x) = memo.get(&(c,a)) { return x; }
        let p = (0..self.v).find(|&p| !self.inc[a*self.v+p]).unwrap();
        let cp = self.j(c,p);
        let r = self.pts(cp).into_iter().filter(|&q| q != c && q != p && self.elation(c,a,p,q)).count();
        memo.insert((c,a), r); r
    }
}

#[target_feature(enable = "avx2")]
unsafe fn shuf(t: __m256i, i: __m256i) -> __m256i {
    let lo = _mm256_permute2x128_si256(t, t, 0x00); let hi = _mm256_permute2x128_si256(t, t, 0x11);
    _mm256_blendv_epi8(_mm256_shuffle_epi8(lo, i), _mm256_shuffle_epi8(hi, i), _mm256_cmpgt_epi8(i, _mm256_set1_epi8(15)))
}
// intercalate の総数。sq: n 行, 1行 32 byte
#[target_feature(enable = "avx2,popcnt")]
unsafe fn intercalates(n: usize, sq: &[[u8;32];32]) -> u32 {
    let mut inv = [[0u8;32];32];
    for r in 0..n { for c in 0..n { inv[r][sq[r][c] as usize] = c as u8; } }
    let mut idb = [0u8;32]; for i in 0..32 { idb[i] = i as u8; }
    let id = _mm256_loadu_si256(idb.as_ptr() as *const __m256i);
    let mask: u32 = (1u32 << n) - 1; let mut t = 0u32;
    for r in 0..n { let a = _mm256_loadu_si256(sq[r].as_ptr() as *const __m256i);
        for s in 0..r { let b = _mm256_loadu_si256(inv[s].as_ptr() as *const __m256i);
            let pi = shuf(b, a); let p2 = shuf(pi, pi);
            t += (_mm256_movemask_epi8(_mm256_cmpeq_epi8(p2, id)) as u32 & mask).count_ones(); } }
    t / 2
}
fn intercalates_plain(n: usize, sq: &[[u8;32];32]) -> u32 {
    let mut t = 0; for r in 0..n { for s in 0..r { for c in 0..n { for d in 0..c {
        if sq[r][c] == sq[s][d] && sq[r][d] == sq[s][c] { t += 1; } } } } } t }

// (群か, F_p への全射準同型があるか)
fn classify(n: usize, p: i32, sq: &[[u8;32];32]) -> (bool, bool) {
    // principal loop isotope: 単位元 0。 x = sq[r][0], y = sq[0][c], x*y = sq[r][c]。記号を付け替えて e=0 にする
    let mut m = vec![vec![0usize; n]; n];
    let e = sq[0][0] as usize; let ren = |s: usize| if s == e { 0 } else if s == 0 { e } else { s };
    for r in 0..n { for c in 0..n { m[ren(sq[r][0] as usize)][ren(sq[0][c] as usize)] = ren(sq[r][c] as usize); } }
    for x in 0..n { assert!(m[0][x] == x && m[x][0] == x); }
    let mut group = true;
    'o: for x in 0..n { for y in 0..n { for z in 0..n { if m[m[x][y]][z] != m[x][m[y][z]] { group = false; break 'o; } } } }
    if group { return (true, true); } // 位数 p^k の群には Z_p への全射が必ずある
    // f(x)+f(y)=f(xy) mod p の解空間の次元 (n 変数, 逐次消去)
    let mut piv: Vec<Option<Vec<i32>>> = vec![None; n]; let mut rank = 0;
    'q: for x in 0..n { for y in 0..n {
        let mut row = vec![0i32; n]; row[x] += 1; row[y] += 1; row[m[x][y]] -= 1;
        for i in 0..n { row[i] = row[i].rem_euclid(p); }
        for i in 0..n { if row[i] != 0 {
            if let Some(b) = &piv[i] { let t = row[i]; for j in i..n { row[j] = (row[j] - t*b[j]).rem_euclid(p); } }
            else { let iv = (1..p).find(|k| k*row[i] % p == 1).unwrap(); for j in i..n { row[j] = row[j]*iv % p; }
                piv[i] = Some(row); rank += 1; break; } } }
        if rank == n { break 'q; } } }
    (group, rank < n)
}

fn main() {
    let a: Vec<String> = std::env::args().collect();
    let n: usize = a[1].parse().unwrap(); let p = if n == 25 { 5 } else { 3 };
    let done: Vec<String> = std::fs::read_to_string(&a[2]).unwrap_or_default().lines().filter_map(|l| l.split('\t').next().map(|s| s.to_string())).collect();
    let mut out = std::fs::OpenOptions::new().create(true).append(true).open(&a[2]).unwrap();
    let mut files = Vec::new();
    for f in &a[3..] { if std::path::Path::new(f).is_dir() {
        let mut d: Vec<_> = std::fs::read_dir(f).unwrap().map(|x| x.unwrap().path().to_string_lossy().to_string()).collect(); d.sort(); files.extend(d); } else { files.push(f.clone()); } }
    for f in files {
        let name = std::path::Path::new(&f).file_name().unwrap().to_string_lossy().to_string();
        if done.contains(&name) { continue; }
        let t0 = std::time::Instant::now();
        let pl = match Plane::load(&f, n) { Ok(x) => x, Err(e) => { println!("{name} BAD {e}"); continue; } };
        let v = pl.v; let k = n+1;
        let (mut ic, mut n2, mut grp, mut nog_rel, mut nog_norel, mut grp_norel) = (0u64,0u64,0u64,0u64,0u64,0u64);
        let mut free_lines = Vec::new(); let mut pairs = Vec::new(); let mut plain_checked = 0;
        let mut mixed = 0u64; // N_2 が1つ以上ある直線の数
        for l in 0..v {
            let pts = pl.pts(l);
            let aff: Vec<usize> = (0..v).filter(|&q| !pl.inc[l*v+q]).collect();
            // cls[i][point] = pts[i] を通る直線の番号 0..n-1
            let mut cls = vec![vec![0u8; v]; k];
            for i in 0..k { let mut idx = HashMap::new();
                for &q in &aff { let z = idx.len(); let e = *idx.entry(pl.j(pts[i], q)).or_insert(z); cls[i][q] = e as u8; } assert!(idx.len() == n); }
            let mut nonfree = vec![false; k*k]; let mut all = true; let mut any = false;
            for i in 0..k { for j in i+1..k {
                let mut cell = [[0u16;32];32];
                for &q in &aff { cell[cls[i][q] as usize][cls[j][q] as usize] = q as u16; }
                for h in j+1..k {
                    let mut sq = [[0u8;32];32]; let ch = &cls[h];
                    for r in 0..n { for c in 0..n { sq[r][c] = ch[cell[r][c] as usize]; } }
                    let t = unsafe { intercalates(n, &sq) };
                    if (i*7+j*5+h+l) % 997 == 0 { assert!(t == intercalates_plain(n, &sq)); plain_checked += 1; }
                    ic += t as u64;
                    if t == 0 { any = true; n2 += 1; let (g, rel) = classify(n, p, &sq);
                        if g { grp += 1; if !rel { grp_norel += 1; } } else if rel { nog_rel += 1 } else { nog_norel += 1 } }
                    else { all = false; nonfree[i*k+j] = true; nonfree[i*k+h] = true; nonfree[j*k+h] = true; }
                } } }
            if all { free_lines.push(l); }
            if any { mixed += 1; }
            for i in 0..k { for j in i+1..k { if !nonfree[i*k+j] { pairs.push((l, pts[i], pts[j])); } } }
        }
        // (3)
        let mut memo = HashMap::new(); let mut cen: HashMap<usize,usize> = HashMap::new(); let mut axs: HashMap<usize,usize> = HashMap::new();
        let mut exc = 0; let (mut by_axis, mut by_center) = (0, 0); let mut minmax = usize::MAX;
        for &(l, x, y) in &pairs {
            let ax = match axs.get(&l) { Some(&z) => z, None => { let s = 1 + pl.pts(l).into_iter().map(|c| pl.nel(c, l, &mut memo)).sum::<usize>(); axs.insert(l, s); s } };
            let mut c2 = [0; 2];
            for (i, &c) in [x, y].iter().enumerate() { c2[i] = match cen.get(&c) { Some(&z) => z, None => {
                let s = 1 + (0..v).filter(|&m| pl.inc[m*v+c]).map(|m| pl.nel(c, m, &mut memo)).sum::<usize>(); cen.insert(c, s); s } }; }
            let c = c2[0].max(c2[1]);
            if ax >= n { by_axis += 1; } if c >= n { by_center += 1; }
            if ax < n && c < n { exc += 1; println!("{name} EXCEPTION line {l} pts {x} {y} ax {ax} c {c2:?}"); }
            minmax = minmax.min(ax.max(c));
        }
        // free line の軸 elation 群の位数
        let fl: Vec<String> = free_lines.iter().take(5).map(|l| format!("{}:{}", l, axs[l])).collect();
        assert!(ic % 7 == 0);
        writeln!(out, "{name}\tfano={}\tN2={n2}\tgrp={grp}\tgrp_norel={grp_norel}\tnongrp_rel={nog_rel}\tnongrp_norel={nog_norel}\tfree_lines={}\t[{}]\tlinesN2={mixed}\tpairs={}\texc={exc}\tby_axis={by_axis}\tby_center={by_center}\tminmax={}\tplainchk={plain_checked}\tsec={:.1}",
            ic/7, free_lines.len(), fl.join(","), pairs.len(), if pairs.is_empty() {0} else {minmax}, t0.elapsed().as_secs_f64()).unwrap();
        out.flush().unwrap();
    }
    println!("finished");
}
