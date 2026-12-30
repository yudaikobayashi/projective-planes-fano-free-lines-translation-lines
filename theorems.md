# A local Bol-type condition: elations, and no Fano subplanes in odd order

This file proves some small statements about a configurational condition UT(V; Z) attached to one pair of points V, Z on a line ℓ of a finite projective plane.

**Novelty: limited.** Each statement follows in a few lines from known theorems on Bol loops (see §10). What may be new is that the hypothesis is a single pair (V; Z), and that the proofs below are self-contained and use no loop theory. We have not seen the full text of Funk–Nagy (1993) or of Pickert's book, which may contain statements of this kind.

**Status.** Proofs by hand, written by AI (Claude, Anthropic) under the author's direction and re-derived step by step in a separate independent pass. Checked numerically on all pairs (V, Z) of the four planes of order 9, of four planes of order 25 and of three planes of order 16. Not peer reviewed.

## 0. Statements

Π is a finite projective plane of order n ≥ 3, ℓ a line, V ≠ Z points of ℓ. UT(V; Z) is defined in §1; E(V, ℓ) is the group of elations with centre V and axis ℓ.

- **Theorem 1** (any n). If UT(V; Z) holds, every cycle of every perspectivity map π of §1 has length dividing n.
- **Theorem 2** (any n). If UT(V; Z) holds and some π has a cycle of length n, then Π is (V, ℓ)-transitive and E(V, ℓ) is cyclic of order n.
  **Corollary (n = p prime).** UT(V; Z) ⇒ Π is (V, ℓ)-transitive.
- **Theorem 3** (n odd). If UT(V; Z) holds, no Fano subplane contains both V and Z.
- **Theorem 4** (n = p², p an odd prime). UT(V; Z) ⇒ Π is (V, ℓ)-transitive, and E(V, ℓ) is abelian of order p².
- **Corollary 1** (n = p or p², p an odd prime). If UT(V; Z) and UT(V′; Z′) hold for two distinct points V, V′ of ℓ, then ℓ is a translation line.
- **Corollary 2** (same n). If UT(V; Z) holds, then no Fano subplane contains V and Y, for every point Y ≠ V of ℓ.

For even n, Theorem 3 and "UT(V; Z) ⇒ (V, ℓ)-transitive" are false (Hall plane and Dempwolff plane of order 16). Oddness is used at the start of §7 and in steps 2, 3 and 5 of §8. For n = p³ and beyond we have no proof (§9), although no counterexample to "n odd and UT(V; Z) ⇒ (V, ℓ)-transitive" occurs in the known planes of orders 9, 25, 27 (36,730 ordered pairs).

### Known facts used

- (F1) A collineation of a projective plane that fixes every line through a point o fixes every point of some line (it is a central collineation).
- (F2) In an affine plane, the translations (dilatations without fixed point, and the identity) form a group; if it is transitive on points, it is abelian and regular.
- (F3) A 2-(n², n, 1) design is an affine plane of order n; two disjoint lines are parallel, and parallelism is an equivalence relation.

## 1. Definitions

Regard ℓ as the line at infinity; points off ℓ are affine points.

- A **column** is a line through V other than ℓ; a **row** is a line through Z other than ℓ. R is the set of the n rows. Affine points are the pairs (column, row), written (c, r).
- For X ∈ ℓ ∖ {V, Z}, an **X-line** is a line through X other than ℓ. An X-line L meets each column and each row in exactly one point; f_L(c) is the row of L ∩ c, a bijection from columns to rows.
- For distinct columns c, x and a point X, the permutation π^X_{c→x} of R sends r to the row of the point where the X-line through (c, r) meets x. Put π^X_{c→c} = 1.
  - (π1) π^X_{x→y} π^X_{c→x} = π^X_{c→y}; in particular π^X_{x→c} = (π^X_{c→x})⁻¹.
  - (π2) If c ≠ x then π^X_{c→x} has no fixed point.
  - (π3) For c ≠ x and rows p ≠ o there is exactly one X with π^X_{c→x}(p) = o.
  - (π4) For fixed X, c, r the map x ↦ π^X_{c→x}(r) is a bijection from columns to rows. In particular π^X_{c→x} ≠ π^X_{c→x′} for x ≠ x′.
- Π_all = { π^X_{c→x} : X, c ≠ x }.
- **UT(V; Z):** for all rows p ≠ o and every column c there is a row s_c(p, o) such that for all x ≠ c and all X,
  π^X_{c→x}(p) = o ⇒ π^X_{c→x}(o) = s_c(p, o).

Geometrically: for two points P = (c, p), O = (c, o) of one column, the map sending a point Q off c to the fourth vertex R of the parallelogram P, O, R, Q (PQ ∥ OR, QR a column) maps the row through O into a single row. This is the Desargues configuration with centre V and axis ℓ with one extra incidence. If it holds for all pairs (V, Z) the affine plane is uno-Thalesian in the sense of Banakh [B, Def. 41.1.1].

## 2. Lemma 1 (elations are the centraliser)

For a permutation g of R the following are equivalent: (i) g commutes with every element of Π_all; (ii) (c, r) ↦ (c, g(r)) extends to an elation with centre V and axis ℓ. Every such elation has this form. Hence E(V, ℓ) ≅ C(Π_all), the centraliser in Sym(R). Since ⟨Π_all⟩ is transitive on R by (π3), C(Π_all) is semiregular; **if ⟨Π_all⟩ is regular on R, then |E(V, ℓ)| = n.**

*Proof.* (i) ⇒ (ii). The map ĝ(c, r) = (c, g(r)) preserves columns and rows. The image of an X-line L is {(c, g f_L(c))}. Fix a column c₁ and let L′ be the X-line through (c₁, g f_L(c₁)); then f_{L′}(c) = π^X_{c₁→c}(g f_L(c₁)) = g π^X_{c₁→c} f_L(c₁) = g f_L(c), so ĝ(L) = L′. Thus ĝ is a collineation of the affine plane preserving every parallel class, so it extends to a collineation fixing ℓ pointwise and fixing all lines through V.
(ii) ⇒ (i), and the form of elations. An elation with centre V and axis ℓ fixes each column and, fixing Z, maps rows to rows, so it has the form (c, r) ↦ (c, g_c(r)) with g_c = g independent of c. Reading the computation above backwards gives g π = π g.
The centraliser of a regular group is regular. ∎

(This is essentially Gleason's lemma; see [D, 3.4.15].)

## 3. Lemma 2 (reflections)

Assume UT(V; Z). Then s_c(p, o) does not depend on c. Put S_o(p) = s(p, o) for p ≠ o and S_o(o) = o. Then S_o is an involution of R (or the identity), and

**(★) π(π(p)) = S_{π(p)}(p) for all π ∈ Π_all and all rows p.**

*Proof.* Let p ≠ o and c ≠ x. By (π3) there is π = π^X_{c→x} with π(p) = o; put s = π(o) = s_c(p, o) ≠ o. Then π⁻¹ = π^X_{x→c} maps s to o, so UT in column x gives π⁻¹(o) = s_x(s, o), and π⁻¹(o) = p. So s_x(s_c(p, o), o) = p. With A_c(p) = s_c(p, o) on R ∖ {o} we get A_x A_c = 1 for all ordered pairs of distinct columns. With three distinct columns c, x, x′: A_x = A_c⁻¹ = A_{x′}, so A_x² = 1 and A_c = A_x. ∎

## 4. Lemma 3 (reflections of the 3-net)

Assume UT(V; Z) and fix X. For a row o define σ_o = σ^X_o on affine points: if the X-line through (c, p) meets row o in column x, then σ_o(c, p) = (x, S_o(p)).

- (a) σ_o is an involution. It maps row r to row S_o(r), column c to the X-line through (c, o), and an X-line L to the column through L ∩ (row o). Its fixed points are exactly the points of row o.
- (b) It is unique: a bijection of the affine points that fixes each point of row o, maps each column to an X-line and each X-line to a column equals σ_o.
- (c) σ_a σ_b σ_a = σ_{S_a(b)}; hence S_a S_b S_a = S_{S_a(b)}.
- (d) σ_b σ_a preserves columns, rows and X-lines. On columns it maps c to the column where the X-line through (c, a) meets row b; if a ≠ b this has no fixed column. On rows it acts as S_b S_a.

*Proof.* (a) If p = o then x = c and (c, o) is fixed. If p ≠ o then π^X_{c→x}(p) = o with x ≠ c, and (★) gives π^X_{c→x}(o) = S_o(p). So σ_o(c, p) lies in column x, on the X-line through (c, o), and in row S_o(p); this gives the images of the three kinds of lines. Involution: the X-line through σ_o(c, p) = (x, S_o p) is the X-line through (c, o), which meets row o in column c, so σ_o(x, S_o p) = (c, S_o S_o p) = (c, p).
(b) The point (c, p) is the intersection of column c with the X-line L through it. The image of column c is an X-line through the fixed point (c, o); the image of L is the column through L ∩ (row o). So the image of (c, p) is σ_o(c, p).
(c) σ_a σ_b σ_a fixes each point of row S_a(b) and interchanges columns and X-lines; apply (b).
(d) σ_a maps column c to the X-line L through (c, a), and σ_b maps L to the column of L ∩ (row b). If a ≠ b, L meets rows a and b in different columns. ∎

So for every X the 3-net with classes (columns, rows, X-lines) is a Bol net with respect to the rows, and its Bol reflections act on the rows by maps S_o that do not depend on X.

## 5. Lemma 4 (geodesic sequences)

Assume UT(V; Z). For rows p ≠ o define (x_k), k ∈ ℤ, by x₀ = p, x₁ = o, x_{k+1} = S_{x_k}(x_{k−1}).

- (a) For fixed X and ρ = σ_{x₁} σ_{x₀}: σ_{x_k} = ρ^k σ_{x₀} for all k.
- (b) m = min{k > 0 : x_k = x₀} is finite, x_{k+m} = x_k, and x₀, …, x_{m−1} are distinct. For all a, b: S_{x_a}(x_b) = x_{2a−b}.
- (c) **m divides n.**
- (d) If π ∈ Π_all and π(p) = o, then π(x_k) = x_{k+1} for all k: the cycle of π through p is (x₀, x₁, …, x_{m−1}).

*Proof.* (a) Note σ_{x₀} ρ σ_{x₀} = ρ⁻¹. By Lemma 3(c), σ_{x_{k+1}} = σ_{x_k} σ_{x_{k−1}} σ_{x_k} = ρ^k σ_{x₀} · ρ^{k−1} σ_{x₀} · ρ^k σ_{x₀} = ρ^{k+1} σ_{x₀}; similarly for negative k.
(b) σ_r determines r (its fixed row), so x_i = x_j ⇔ ρ^{i−j} = 1; m is the order of ρ. Then σ_{x_a} σ_{x_b} σ_{x_a} = ρ^{2a−b} σ_{x₀} = σ_{x_{2a−b}}, and the left side is σ_{S_{x_a}(x_b)}.
(c) By Lemma 3(d), ρ^k = σ_{x_k} σ_{x₀} has no fixed column if x_k ≠ x₀ and is the identity on columns if x_k = x₀. So all cycles of ρ on the n columns have length m.
(d) By (★), π(x_{k−1}) = x_k implies π(x_k) = S_{x_k}(x_{k−1}) = x_{k+1}; apply (★) to π⁻¹ for the other direction. ∎

Theorem 1 is (c) and (d).

## 6. Theorem 2 and prime order

*Proof of Theorem 2.* Let p be a point of an n-cycle of π₀ and o = π₀(p). By Lemma 4(d) the geodesic sequence has period n, so R = {x₀, …, x_{n−1}}. Let ζ be the n-cycle x_k ↦ x_{k+1}. By Lemma 4(d), **every π ∈ Π_all with π(p) = o equals ζ.** Fix X. For each column c there is by (π4) exactly one column t(c) ≠ c with π^X_{c→t(c)}(p) = o, and π^X_{c→t(c)} = ζ. By (π1), π^X_{c→t^k(c)} = ζ^k, and t^k(c) = c ⇔ n | k, so c, t(c), …, t^{n−1}(c) are all columns. Hence Π_all ⊂ ⟨ζ⟩, which is regular, and Lemma 1 gives E(V, ℓ) ≅ C(⟨ζ⟩) = ⟨ζ⟩. ∎

*Corollary (n = p prime).* By Theorem 1 and (π2) every cycle has length p; apply Theorem 2. ∎

## 7. Theorem 3 (odd order)

**Oddness enters here: there is no fixed-point-free involution on n columns.**

Assume n odd and UT(V; Z). Then:

- (a) S_o(p) = p ⇒ p = o.
- (b) No π ∈ Π_all has a 2-cycle.
- (c) No Fano subplane contains V and Z.
- (d) Every geodesic sequence has odd period, and for rows u, v there is exactly one a with S_a(u) = v (the *midpoint*).

*Proof.* (a) Let S_o(p) = p with p ≠ o. Fix X, and for a column c′ let f(c′) be the column in which the X-line through (c′, p) meets row o; f(c′) ≠ c′. The map π = π^X_{c′→f(c′)} has π(p) = o, so π(o) = S_o(p) = p by (★). Thus π⁻¹ = π^X_{f(c′)→c′} maps p to o, which means f(f(c′)) = c′. So f is a fixed-point-free involution on n columns, impossible for n odd.
(b) If π interchanges p and o then S_o(p) = π(o) = p by (★), contradicting (a).
(c) Let F be a Fano subplane containing V and Z; then ℓ = VZ is a line of F; let X be its third point. The other four points of F form a quadrangle of affine points with diagonal points V, Z, X: its vertices are (c, p), (c, o), (x, p), (x, o) for two columns c, x and two rows p, o, and the two lines of F through X join (c, p) to (x, o) and (c, o) to (x, p). So π^X_{c→x} interchanges p and o, contradicting (b).
(d) If the period were m = 2h, Lemma 4(b) gives S_{x_h}(x₀) = x_{2h} = x₀ with x_h ≠ x₀, contradicting (a). Existence of the midpoint: in the sequence with x₀ = u, x₁ = v put a = x_{(m+1)/2}; then S_a(x₀) = x_{m+1} = x₁. Uniqueness: let S_a(u) = S_{a′}(u) = v. If u = v then a = a′ = u by (a). Otherwise the sequence y₀ = u, y₁ = a has y₂ = v, and (y_{2k}) is the geodesic sequence from u, v, with the same odd period m; so a = y_{m+1} is its ((m+1)/2)-th term, and the same holds for a′. ∎

## 8. Theorem 4 (n = p², p an odd prime)

We show that ⟨Π_all⟩ is an abelian group of order p², regular on R; Lemma 1 then gives the theorem.

**Step 1.** By Theorem 1 every geodesic sequence has period p or p². If some period is p², a map π with p ↦ o has a p²-cycle and Theorem 2 applies. Assume from now on that **all periods are p**.

**Step 2 (an affine plane 𝔸 on R).** Call the point set {x₀, …, x_{p−1}} of a geodesic sequence a *line*. By Lemma 4(b) the sequence starting from two distinct points x_i, x_j of a line is (x_{i+k(j−i)}), which runs through the same set since p is prime. So two distinct points of R lie on exactly one line; lines have p points and R has p² points, so by (F3) (R, lines) is an affine plane 𝔸 of order p. Each S_o is a collineation of 𝔸 (Lemma 3(c)) fixing every line through o. By (F1) it is a central collineation of the projective closure. By Theorem 3(a) (**oddness**) its only affine fixed point is o, so its axis is the line at infinity of 𝔸: S_o is a dilatation of order 2 with centre o.

**Step 3 (𝔸 = AG(2, p) and S_o(x) = 2o − x).** For a ≠ b, S_a S_b is a dilatation without fixed point (a fixed point w would give S_a(w) = S_b(w), so a = b by uniqueness of midpoints, Theorem 3(d) — **oddness**), i.e. a translation. For u ≠ v with midpoint a, S_a S_u maps u to v. So the translation group 𝒯 of 𝔸 is transitive, hence by (F2) abelian and regular of order p². The translations with a given direction form a subgroup of order p; there are p + 1 of them, pairwise meeting trivially, so 𝒯 ≅ Z_p × Z_p. Identify R with 𝒯 = F_p², written additively, via a base point. Since S_u (S_a S_u) S_u = (S_a S_u)⁻¹, S_u inverts 𝒯 and S_u(x) = 2u − x. Geodesic sequences are arithmetic progressions.

**Step 4 (the shape of π).** Each π ∈ Π_all has no fixed point and each of its cycles is a geodesic sequence, that is, a line of 𝔸 on which π adds a constant vector. The cycles partition R into p disjoint lines, which are therefore parallel, with a common direction ⟨d⟩, the *direction of π*:
π(r) = r + λ(r + ⟨d⟩)·d with λ: R/⟨d⟩ → F_p ∖ {0}. If λ is constant, π is a translation.

**Step 5 (fix X; the group Γ₀).** Let Γ₀ = ⟨σ_a σ_b : a, b ∈ R⟩ with σ = σ^X. By Lemma 3(d) each γ ∈ Γ₀ preserves columns, rows and X-lines; write ρ(γ) for its action on rows and γ^C for its action on columns. We have ρ(σ_a σ_b) = S_a S_b = t_{2(a−b)}, where t_v is the translation by v. Since p is **odd**, ρ(Γ₀) = 𝒯. If ρ(γ) = t_v then γ(c, r) = (γ^C(c), r + v), and since γ preserves X-lines,

(E) π^X_{γ^C(c)→γ^C(x)} = t_v π^X_{c→x} t_v⁻¹ for all c ≠ x.

- Let K = ker ρ. If κ ∈ K fixes a column c, then (E) gives π^X_{c→κ^C(x)} = π^X_{c→x}, so κ^C(x) = x by (π4) and κ = 1. So K is semiregular on the p² columns, |K| divides p², and Γ₀ is a p-group.
- Put γ_a = σ_a σ_e, e = 0. By Lemma 3(d), γ_a^C(c) is the column x with π^X_{c→x}(0) = a. By (π4), Γ₀ is transitive on columns.
- Fix a column c₀ and let H be its stabiliser in Γ₀. Then |H| = |Γ₀|/p² = |K| and H ∩ K = 1, so ρ is injective on H. Let W = ρ(H) ≤ F_p²; |W| ∈ {1, p, p²}.
- **H fixes every column.** Let h ∈ H with ρ(h) = t_w. By (E) with c = c₀, π^X_{c₀→h^C(x)} = t_w π^X_{c₀→x} t_w⁻¹, and conjugation by a translation does not change the direction. For a direction ⟨d⟩ let D_d be the set of columns x ≠ c₀ such that π^X_{c₀→x} has direction ⟨d⟩. The direction of π^X_{c₀→x} is ⟨π^X_{c₀→x}(0)⟩, so |D_d| = p − 1 by (π4). The p-group H preserves each D_d and p − 1 < p, so H fixes each element of D_d.
- Hence by (E), **every π^X_{c→x} commutes with t_w for all w ∈ W.**

**Step 6 (λ is constant).**

- W = F_p²: π^X_{c→x} commutes with all translations, so π(r) = π(0) + r.
- |W| = p, W = ⟨w⟩: if π = π^X_{c→x} has direction ⟨d⟩ ≠ ⟨w⟩, then π(r + w) = π(r) + w gives λ(r + w + ⟨d⟩) = λ(r + ⟨d⟩); as w generates R/⟨d⟩, λ is constant. For π^X_{c→y} of direction ⟨w⟩, choose u ∉ ⟨w⟩ and the column x with π^X_{c→x}(0) = u (x ≠ c, y); then π^X_{c→x} has direction ⟨u⟩ ≠ ⟨w⟩ and equals t_u. By (π1), π^X_{x→y} = π^X_{c→y} t_u⁻¹ maps u to π^X_{c→y}(0) ∈ ⟨w⟩, so its direction is not ⟨w⟩ and it is a translation; hence so is π^X_{c→y} = π^X_{x→y} t_u.
- W = 0: ρ is an isomorphism Γ₀ ≅ 𝒯, so Γ₀ is abelian and transitive on columns. Let c ≠ x and a = π^X_{c→x}(0), so x = γ_a^C(c). For r ∈ R take γ with ρ(γ) = t_r and put c″ = (γ^C)⁻¹(c). By commutativity γ^C(γ_a^C(c″)) = γ_a^C(c) = x, and (E) gives π^X_{c→x}(r) = (t_r π^X_{c″→γ_a^C(c″)} t_r⁻¹)(r) = π^X_{c″→γ_a^C(c″)}(0) + r = a + r.

**Step 7.** X was arbitrary, so Π_all ⊂ 𝒯; since ⟨Π_all⟩ is transitive it equals 𝒯 and is regular. By Lemma 1, E(V, ℓ) ≅ C(𝒯) = 𝒯. ∎

*Proof of Corollary 1.* By the corollary of Theorem 2 and by Theorem 4, Π is (V, ℓ)- and (V′, ℓ)-transitive; then the group of all elations with axis ℓ has order n² [D, 3.1.18].

*Proof of Corollary 2.* Π is (V, ℓ)-transitive. Then UT(V; Y) holds for every Y ≠ V on ℓ: with rows now taken through Y, E(V, ℓ) is regular on the rows and Π_all lies in its centraliser, which is also regular, so π ∈ Π_all is determined by π(p) = o, and π(o) depends only on p and o. Apply Theorem 3. (This also follows from the lemma in the README.) ∎

## 9. What is open

"n odd and UT(V; Z) ⇒ (V, ℓ)-transitive" is not proved for n = p³ and beyond. By Lemmas 1 and 3 it is equivalent to: the coordinate loops of the Bol nets (V, Z, X), X ∈ ℓ, which share the same reflections S_o, are all one and the same group. At order 27 the elementary abelian group and the Heisenberg group of exponent 3 have the same reflections x ↦ 2o − x, and one can build a 4-net of order 27 with classes V, Z, X, X′ that uses one group for X and the other for X′, satisfies the UT condition restricted to X, X′, and has only 3 permutations commuting with all π. So a proof must use all points of ℓ at once.

## 10. Relation to known results

- The condition that the nets (V, Z, X) are Bol nets is Bol's (P, R, ℓ)-postulate of Klingenberg and Burn; see Penttila and Siciliano [PS, p. 2].
- **Theorem 2 for prime order** follows from Lemma 3 and the theorem that a Bol loop of prime order is a cyclic group (Robinson [R]; a proof is in Banakh [B, Cor. 29.5.11]). The version with the hypothesis for all directions is [B, Thm. 36.6.1].
- **Theorem 4** follows from Lemma 3 and Burn's theorem that a Bol loop of order p² is a group [Bu78]: the group is abelian, and in an abelian group of odd order the translations are determined by the reflections x ↦ 2o − x, so all nets (V, Z, X) give the same group.
- **Theorem 3** follows from Lemma 3 and the fact that the order of an element of a finite Bol loop divides the order of the loop [B, Cor. 29.5.10]. The version for all directions is [B, Prop. 36.5.5].
- The closest earlier statement we found is Burn [Bu68, Lemma 3.2]: uniqueness of harmonic conjugates for points and for lines, for all Z, with the conjugate distinct from the original point, implies (A, b)-transitivity, with no assumption on the order. Compared with it, the statements above assume the condition for one Z only and no dual condition, obtain "distinct from the original point" from oddness, and are restricted to orders p and p².
- Not seen in full text: Funk and Nagy, On collineation groups generated by Bol reflections, J. Geom. 48 (1993); Pickert, *Projektive Ebenen*; Klingenberg's papers of 1952 and 1955; the text of [R] and [Bu78] (abstracts and secondary sources only).

## References

- [B] T. Banakh, *Linear Geometry and Algebra*, arXiv:2506.14060.
- [Bu68] R. P. Burn, The uniqueness of the harmonic construction, Math. Z. 106 (1968), 332–336.
- [Bu78] R. P. Burn, Finite Bol loops, Math. Proc. Cambridge Philos. Soc. 84 (1978), 377–385.
- [D] P. Dembowski, *Finite Geometries*, Springer, 1968.
- [PS] T. Penttila and A. Siciliano, Bol quasifields, Math. Commun. 25 (2020), 1–12.
- [R] D. A. Robinson, Bol loops, Trans. Amer. Math. Soc. 123 (1966), 341–354.
