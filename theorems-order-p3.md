# Order p³: group nets with the condition UT(V; Z) give (V, ℓ)-transitivity

This file continues `theorems.md` of the repository projective-planes-fano-free-lines-translation-lines, cited as [T]. It proves two statements about a finite projective plane of order p³, p an odd prime, for one point V on a line ℓ.

**Novelty: limited.** Under the hypothesis of Theorem B it is known that E(V, ℓ) ≠ 1: this is Gleason's argument (Gleason 1956; Dembowski [D, 3.4.15, 3.4.21]; Banakh [B, Thm. 13.7.9]), which works with the flag (V, ℓ) fixed and for every prime power order, combined with the theorem that Moufang loops of order p³ are groups. The criterion "all the nets give one and the same group" for (V, ℓ)-transitivity, used at the start of §4, is [D, 3.4.16] (Kegel–Lüneburg). What may be new is the step from E(V, ℓ) ≠ 1 to full (V, ℓ)-transitivity in order p³ (Theorem B), and Theorem A, whose hypothesis concerns only the nets (V, Z, X) through one fixed point Z and to which Gleason's argument does not apply. We found no statement of this local kind in the literature we could read; the theorem of Kallaher (1968) that we read assumes a condition on all ternary rings of the plane. Not seen in full text: Lüneburg (1961), Kegel–Lüneburg (1963), the original paper of Gleason (1956), Funk–Nagy (1993), Pickert's book, Leong–Rajah (1997). These may contain statements of this kind.

**Status.** Proofs by hand, written by AI (Claude, Anthropic) under the author's direction and re-derived step by step in a separate independent pass. For p = 3, Lemma 7, the classification of §2.3 and the counting steps of §5 and §6 were checked numerically (this is a check of the individual steps, not a search over planes). Not peer reviewed.

## 0. Statements

Π is a finite projective plane of order n, ℓ a line, V ≠ Z points of ℓ. We use the notation and Lemmas 1–4 of [T]: columns, rows, R, X-lines, the permutations π^X_{c→x} with the properties (π1)–(π4), the set Π_all, the condition UT(V; Z), the maps S_o and the identity (★), the reflections σ_o, and the elation group E(V, ℓ). A *group net* is defined in §1.

- **Theorem A.** Let n = p³, p an odd prime. If UT(V; Z) holds and, for every X ∈ ℓ ∖ {V, Z}, the 3-net (V, Z, X) is a group net, then Π is (V, ℓ)-transitive, and |E(V, ℓ)| = p³.
- **Theorem B.** Let n = p³, p an odd prime, and fix V. If UT(V; Z) holds for **every** Z ∈ ℓ ∖ {V}, then Π is (V, ℓ)-transitive.

Theorem B follows from Theorem A and the theorem that a Moufang loop of order p³ is a group (§7). A second proof of Theorem B, which uses Gleason's argument and avoids §5 and most of §6, is given in §8.

- **Remark** (a consequence of known results only, §8). Let n = p⁴, p ≥ 5 a prime. If UT(V; Z) holds for every Z ∈ ℓ ∖ {V}, then E(V, ℓ) ≠ 1.

The statement "n odd and UT(V; Z) for one pair (V; Z) ⇒ (V, ℓ)-transitive" of [T, §9] remains unproved, also for n = p³ (§9).

## 1. Group nets and the common abelian group (R, +)

To keep the letter p for the prime, rows are denoted by a, b, o, r, s, k in this file; the identity (★) of [T, Lemma 2] reads π(π(b)) = S_{π(b)}(b) for all π ∈ Π_all and all rows b.

A point X ∈ ℓ ∖ {V, Z} is called a *direction*. The 3-net (V, Z, X) is the net on the affine points whose three classes are the columns, the rows and the X-lines.

Fix a base column c₀ and a base row e. For a direction X put

𝓛_X = { π^X_{c₀→x} : x a column }.

By (π4) this is a set of n permutations of R that is sharply transitive on R, and it contains 1. For r ∈ R let λ^X_r be the element of 𝓛_X with λ^X_r(e) = r, and put r ∗_X s = λ^X_r(s). Then (R, ∗_X) is a loop with identity e. It is a coordinate loop of the 3-net (V, Z, X): put φ_X(c) = π^X_{c₀→c}(e) for a column c (a bijection from columns to R by (π4)), give the affine point (c, r) the coordinates x = φ_X(c) and y = the row in which the X-line through (c, r) meets c₀; then r = π^X_{c₀→c}(y) = x ∗_X y. So the columns are the sets "x constant", the X-lines are the sets "y constant", and the rows are the sets "x ∗_X y constant".

**(G_X):** 𝓛_X is a group (hence a regular permutation group on R).

Since the elements of 𝓛_X are the left translations of (R, ∗_X), (G_X) holds if and only if this loop is a group. A 3-net is a *group net* if its coordinate loops are groups; so (G_X) says that the 3-net (V, Z, X) is a group net. From now on in §1–§6 we assume (G_X) for every direction X. Then by (π1) every π^X_{c→x} = π^X_{c₀→x} (π^X_{c₀→c})⁻¹ lies in 𝓛_X.

### 1.1 The core does not depend on X

Assume UT(V; Z). Let o ≠ b be rows and g = o ∗_X b⁻¹ (inverse in the group (R, ∗_X)). Then λ^X_g ∈ Π_all and λ^X_g(b) = o, so (★) gives

S_o(b) = λ^X_g(o) = o ∗_X b⁻¹ ∗_X o.

So for every direction X the core (a, b) ↦ a ∗_X b⁻¹ ∗_X a of the group (R, ∗_X) is the same map S_a(b). In particular the following do not depend on X: the inverse b⁻¹ = S_e(b); the map P_a(b) = a ∗ b ∗ a = S_a S_e(b); the square a ∗ a = P_a(e); and, because n is odd, the square root a^{1/2} (the inverse of the bijection a ↦ P_a(e)).

### 1.2 Baer's correspondence (n = p³)

A group of order p³ has nilpotency class at most 2. In a group (R, ∗) of odd order and class at most 2 put

x ⊕ y = x^{1/2} ∗ y ∗ x^{1/2} = P_{x^{1/2}}(y).

Then x ⊕ y = x ∗ y ∗ [y, x]^{1/2}, and (R, ⊕) is an abelian group: commutativity follows from [x, y] = [y, x]⁻¹, and associativity from the facts that commutators are central and that the commutator is bimultiplicative. (The decomposition x^{1/2} ∗ y ∗ x^{1/2} = x ∗ y ∗ [y, x^{1/2}] requires only division by 2, so p = 3 is allowed.)

Since P and the square root do not depend on X (§1.1), **the operation ⊕ does not depend on X.** We write it as +. Its neutral element is e = 0, the inverse of x is −x = x⁻¹, 2x = x ∗_X x, and S_a(b) = 2a − b.

Put κ_X(x, y) = [x, y]_X, the commutator in the group (R, ∗_X), regarded as an element of R. For a central element z of (R, ∗_X) we have z ∗_X w = z^{1/2} ∗_X w ∗_X z^{1/2} = z + w, so on the centre ∗_X and + agree, and the bimultiplicativity of commutators in class ≤ 2 becomes biadditivity. Hence

**x ∗_X y = x + y + ½ κ_X(x, y),**

where κ_X is biadditive and alternating with respect to +, and its values lie in Rad(κ_X) = { z : κ_X(z, ·) = 0 }, which is the centre of (R, ∗_X).

A subgroup N of (R, +) with κ_X(N, N) ⊂ N is a subgroup of (R, ∗_X). If N ⊃ κ_X(R, R), it is normal in (R, ∗_X) and its cosets in (R, ∗_X) are its cosets in (R, +).

### 1.3 Classification of the structures

(R, +) is an abelian group of order p³, the same for all directions.

- **(R, +) cyclic.** Then κ_X = 0.
- **(R, +) ≅ Z_{p²} × Z_p = ⟨u⟩ ⊕ ⟨v⟩.** κ_X is determined by w = κ_X(u, v). We have pw = κ_X(u, pv) = 0, so w = i·pu + j·v with integers i, j; and κ_X(u, w) = κ_X(v, w) = 0 because w ∈ Rad(κ_X). From 0 = κ_X(u, w) = j·w we get w = 0 or jv = 0; in both cases w ∈ pR = ⟨pu⟩. Hence κ_X = μ_X · ω · pu, where μ_X ∈ F_p and ω is the determinant on R/pR ≅ F_p². The group (R, ∗_X) is abelian if and only if μ_X = 0; if μ_X ≠ 0 its centre is pR.
- **(R, +) ≅ F_p³.** If κ_X ≠ 0, then Rad(κ_X) is a proper subspace containing the image of κ_X, and an alternating map cannot have a radical of codimension 1; so Rad(κ_X) has dimension 1. Put W_X = Rad(κ_X) = Im(κ_X), the *centre* of X, a line through the origin. Then κ_X(x, y) = ω_X(x, y) z_X with z_X a generator of W_X and ω_X an alternating form with radical W_X. For a given line W, κ_X is determined up to one of p − 1 scalar factors.

The *structure* of a direction X is the map κ_X. In the case F_p³ it is either "abelian" (κ_X = 0) or given by a centre W and a scalar.

### 1.4 When two translations agree somewhere

Let g, g′ ∈ R ∖ {0} and X ≠ X′. The permutations λ^X_g and λ^{X′}_{g′} take the same value at some point k
⇔ g − g′ = ½ (κ_{X′}(g′, k) − κ_X(g, k)) for some k
⇔ **g − g′ ∈ Im(κ_{X′}(g′, ·) − κ_X(g, ·)).**
(The map k ↦ κ_{X′}(g′, k) − κ_X(g, k) is additive, so its image is a subgroup of (R, +) and is closed under halving.) In this case we call the pair (g, g′) *forbidden* (for X, X′).

## 2. Conditions coming from the plane

For columns c₁ ≠ c and a direction X put g_X(c₁→c) = π^X_{c₁→c}(0) ∈ R ∖ {0} (by (π2)). Then π^X_{c₁→c} = λ^X_{g_X(c₁→c)}. Recall φ_X(c) = g_X(c₀→c).

- **(P1)** g_X(c₁→c) = φ_X(c) ∗_X φ_X(c₁)⁻¹, by (π1). If N is a subgroup of (R, +) with N ⊃ κ_X(R, R), then g_X(c₁→c) ≡ φ_X(c) − φ_X(c₁) (mod N).
- **(P2)** For fixed c₁ ≠ c, the map X ↦ g_X(c₁→c) is a **bijection** from ℓ ∖ {V, Z} to R ∖ {0}. (This is (π3) with first row 0.)
- **(P3)** For c₁ ≠ c and X ≠ X′, the pair (g_X(c₁→c), g_{X′}(c₁→c)) is not forbidden. (By (π3), π^X_{c₁→c} and π^{X′}_{c₁→c} never take the same value at the same row.)

For a subgroup N of (R, ∗_X) define an equivalence relation on the columns by c ~ c₁ :⇔ c = c₁ or g_X(c₁→c) ∈ N. Write 𝒫_X(N) for the resulting partition. By (P1) its classes are the preimages under φ_X of the right cosets of N; each class has |N| columns. We say that X and X′ **share 𝒫(N)** if N is a subgroup of both (R, ∗_X) and (R, ∗_{X′}) and 𝒫_X(N) = 𝒫_{X′}(N).

**Lemma 5 (pigeonhole).** Let {0} ≠ N ≠ R. It is impossible that all directions X share one partition 𝒫 = 𝒫_X(N).

*Proof.* Take columns c, c₁ in different classes. Then g_X(c₁→c) ∉ N for all X. By (P2), g_X(c₁→c) runs through all of R ∖ {0}, so N ∖ {0} = ∅, a contradiction. ∎

**Lemma 6 (two directions of different structure share a partition).** Let X ≠ X′ and let N be a subgroup of (R, +) with κ_X(R, R) + κ_{X′}(R, R) ⊂ N. Suppose:

> if g ≡ g′ (mod N) and at least one of g, g′ is not in N, then (g, g′) is forbidden.

Then X and X′ share 𝒫(N).

*Proof.* Define δ from the columns to R/N by δ(c) = (φ_X(c) − φ_{X′}(c)) mod N. If c ≠ c₁ and δ(c) = δ(c₁), then by (P1) g_X(c₁→c) ≡ g_{X′}(c₁→c) (mod N), and by (P3) and the hypothesis both lie in N. So each fibre of δ is contained in a class of 𝒫_X(N). There are at most |R/N| fibres, each with at most |N| elements, and together they have n elements; so the fibres are exactly the classes of 𝒫_X(N). The same holds for 𝒫_{X′}(N). ∎

**Lemma 7 (the hypothesis of Lemma 6).** The hypothesis of Lemma 6 holds for the following pairs X, X′ and subgroups N.

1. (R, +) = F_p³; X abelian, X′ with centre W; N = W.
2. (R, +) = F_p³; X and X′ with the same centre W and κ_X ≠ κ_{X′}; N = W.
3. (R, +) = F_p³; X and X′ with centres W ≠ W′; N = W + W′ (a 2-dimensional subspace).
4. (R, +) = Z_{p²} × Z_p; μ_X ≠ μ_{X′}; N = pR.

Moreover:

5. (R, +) = F_p³; X and X′ with centres W ≠ W′. If g ∈ W ∖ {0}, g′ ∉ W′ and g′ − g ∈ W′, then (g, g′) is forbidden.

*Proof.* We look at the image I = Im(κ_{X′}(g′, ·) − κ_X(g, ·)) of §1.4.

1. κ_X = 0. If g ≡ g′ (mod W) and one of them is not in W, then g′ ∉ W, and I = Im κ_{X′}(g′, ·) = W ∋ g − g′.
2. κ_X = μ ω z and κ_{X′} = μ′ ω z with μ ≠ μ′, both nonzero. If g ≡ g′ (mod W) and g ∉ W, then ω(g′, ·) = ω(g, ·) ≠ 0, the difference is (μ′ − μ) ω(g, ·) z, and I = W ∋ g − g′.
3. Put H = W + W′. If g ≡ g′ (mod H) and one of them is not in H, then neither is. The kernels of the functionals ω_X(g, ·) and ω_{X′}(g′, ·) are the 2-dimensional subspaces ⟨g, W⟩ and ⟨g′, W′⟩, which meet H in W and in W′ respectively, so they are different. Hence the two functionals are linearly independent and I = ⟨z_X, z_{X′}⟩ = H ∋ g − g′.
4. Let g ≡ g′ (mod pR) and g ∉ pR. The images in R/pR satisfy ḡ = ḡ′ ≠ 0. The difference is (μ′ − μ) ω(ḡ, ·) pu ≠ 0, and I = pR ∋ g − g′.
5. κ_X(g, ·) = 0, so I = Im κ_{X′}(g′, ·) = W′ ∋ g − g′. ∎

(For p = 3, items 1–5 were also checked by brute force, comparing the permutations of the groups directly.)

## 3. Plan of the proof of Theorem A

If all directions have the same structure, then all 𝓛_X are one and the same regular group 𝓛, and Π_all ⊂ 𝓛. By [T, Lemma 1], Π is (V, ℓ)-transitive and |E(V, ℓ)| = p³. (That (V, ℓ)-transitivity is equivalent to the coincidence of these groups is [D, 3.4.16].)

So assume that at least two structures occur; we derive a contradiction in each case: §4 for (R, +) cyclic or Z_{p²} × Z_p, §5 for F_p³ with an abelian direction, §6 for F_p³ without one.

## 4. Proof of Theorem A: (R, +) cyclic or Z_{p²} × Z_p

- **Cyclic.** There is only one structure.
- **Z_{p²} × Z_p.** Let N = pR, of order p. Two directions with μ_X ≠ μ_{X′} share 𝒫(N) by Lemma 7(4) and Lemma 6. Since at least two values of μ occur, every direction has a direction with a different μ, and two directions with the same μ share 𝒫(N) through a third one. So all directions share 𝒫(N), contradicting Lemma 5.

## 5. Proof of Theorem A: (R, +) = F_p³ with an abelian direction

Suppose there are an abelian direction X₁ and a non-abelian direction. Let 𝒲 ≠ ∅ be the set of centres that occur, a ≥ 1 the number of abelian directions, and h_W the number of directions with centre W.

(i) For each W ∈ 𝒲, all abelian directions and all directions with centre W share 𝒫(W). (An abelian direction and a direction with centre W: Lemma 7(1) and Lemma 6. Two abelian directions: through a direction with centre W. Two directions with centre W: through X₁.)

(ii) **a + h_W ≤ p − 1 for each W ∈ 𝒲.** Choose columns c₁ ≠ c with φ_{X₁}(c) − φ_{X₁}(c₁) ∈ W ∖ {0}. By (i), every direction Y that is abelian or has centre W satisfies g_Y(c₁→c) ∈ W ∖ {0}, and by (P2) these values are distinct.

(iii) Every direction is abelian or has a centre in 𝒲, so by (ii)

p³ − 1 = a + Σ_{W ∈ 𝒲} h_W ≤ a + (p² + p + 1)(p − 1 − a) = p³ − 1 − a(p² + p) < p³ − 1,

a contradiction. ∎

## 6. Proof of Theorem A: (R, +) = F_p³ without an abelian direction

Suppose no direction is abelian and at least two structures occur. In this section a *line* is a 1-dimensional subspace and a *plane* is a 2-dimensional subspace of R = F_p³.

(a) **Only one centre W occurs.** Two directions with different scalars share 𝒫(W) by Lemma 7(2) and Lemma 6. By the argument of §4, all directions share 𝒫(W), contradicting Lemma 5.

(b) Let H be a plane containing at least two centres, and 𝒴_H = { Y : W_Y ⊂ H }. Then all directions in 𝒴_H share 𝒫(H). (Two directions with different centres: directly by Lemma 7(3) and Lemma 6. Two directions with the same centre: through a direction whose centre is another centre in H.) Write 𝒫_H for this partition and c ~_H c₁ for its equivalence relation: c ~_H c₁ ⇔ g_Y(c₁→c) ∈ H, for any Y ∈ 𝒴_H.

(c) **All centres lie in one plane H, and there are at least two.** Then 𝒴_H is the set of all directions, contradicting Lemma 5.

(d) **The centres span R.** Let W ∈ 𝒲. There are W′, W″ ∈ 𝒲 with W + W′ ≠ W + W″ (otherwise all centres lie in one plane). By (b), two directions Y, Y′ with centre W share 𝒫(W + W′) and 𝒫(W + W″). Since g ∈ W ⇔ g ∈ (W + W′) ∩ (W + W″), the partition 𝒫_Y(W) is the common refinement of these two, and so is 𝒫_{Y′}(W). Hence **all directions with centre W share 𝒫(W).** Write 𝒫_W for it and c ~_W c₁ for its equivalence relation: c ~_W c₁ ⇔ g_Y(c₁→c) ∈ W for the directions Y with centre W.

As in §5(ii), h_W ≤ p − 1. Now Σ_{W ∈ 𝒲} h_W = p³ − 1 = (p² + p + 1)(p − 1), and there are only p² + p + 1 lines, so **every line W is a centre, and h_W = p − 1.** Consequently every plane is as in (b); and if c ~_W c₁ with c ≠ c₁, the values g_Y(c₁→c) for the p − 1 directions Y with centre W are all the elements of W ∖ {0}.

(e) Fix a column c₁. For c ≠ c₁ let T_c = { planes H : c ~_H c₁ }.

- Let H₁ ≠ H₂ be in T_c and W = H₁ ∩ H₂. A direction Y with centre W lies in 𝒴_{H₁} ∩ 𝒴_{H₂}, so g_Y(c₁→c) ∈ W. Then c ~_{H₃} c₁ for every plane H₃ containing W. So if T_c contains two planes, it contains all planes through their common line W. If it also contains a plane H not through W, then for every line W′ of H the planes H and W + W′ lie in T_c and meet in W′, so T_c contains all planes through W′; every plane contains a line of H, so T_c is the set of all planes. Hence T_c is one of: the empty set; a single plane; the set of all planes containing some line; the set of all planes. Moreover c ~_W c₁ ⇔ T_c ⊃ { planes containing W }.
- Count. Let ν₃ = #{ c : T_c is the set of all planes } and ν₀ = #{ c : T_c = ∅ }. For each line W, #{ c ≠ c₁ : c ~_W c₁ } = p − 1, so #{ c : T_c is the set of planes containing W } = p − 1 − ν₃. For each plane H, #{ c ≠ c₁ : c ~_H c₁ } = p² − 1, so #{ c : T_c = {H} } = p² − 1 − ν₃ − (p + 1)(p − 1 − ν₃) = p ν₃. Summing over all c ≠ c₁:
  ν₃ + (p² + p + 1)(p − 1 − ν₃) + (p² + p + 1) p ν₃ + ν₀ = p³ − 1,
  that is, p³ ν₃ + ν₀ = 0. So **ν₃ = ν₀ = 0.**
- Hence for each c ≠ c₁ there is exactly one line W_c with c ~_{W_c} c₁, and c ≁_W c₁ for every other line W.

(f) Let c ≠ c₁, W₀ = W_c, let W ≠ W₀ be a line, Y a direction with centre W, and H = W₀ + W. Since H ∈ T_c, g_Y(c₁→c) ∈ H. Since c ≁_W c₁, g_Y(c₁→c) ∉ W. So g_Y(c₁→c) = w₀ + w with w₀ ∈ W₀ ∖ {0} and w ∈ W. By (d) there is a direction X₀ with centre W₀ and g_{X₀}(c₁→c) = w₀. By Lemma 7(5), applied to X = X₀, X′ = Y, g = w₀, g′ = w₀ + w, the pair (g, g′) is forbidden, contradicting (P3). ∎

§4, §5 and §6 prove Theorem A.

## 7. Proof of Theorem B

Assume UT(V; Z′) for every Z′ ∈ ℓ ∖ {V}. Fix Z. For each X ∈ ℓ ∖ {V, Z}, the 3-net (V, Z, X) is

- a Bol net with respect to the rows, by UT(V; Z) and [T, Lemma 3]: for each row o there is an involution σ_o of the net that fixes o pointwise and interchanges the columns and the X-lines;
- a Bol net with respect to the X-lines, by UT(V; X) and the same lemma with the roles of Z and X interchanged: for each X-line L there is an involution τ_L of the net that fixes L pointwise and interchanges the columns and the rows.

The involution τ_L σ_o τ_L fixes the column τ_L(o) pointwise and interchanges the rows and the X-lines; every column has the form τ_L(o). So the net is a Bol net with respect to the columns as well. The coordinate loops of a 3-net that is a Bol net with respect to all three classes are Moufang loops. (Two classes already suffice: a loop that is both left Bol and right Bol is Moufang.) A Moufang loop of order p³ is a group [B, Thm. 42.3.8] (the theorem there covers order pᵏ with k ≤ 3 for p ∈ {2, 3} and k ≤ 4 for p ≥ 5; for odd p and order p³ see also Leong–Rajah [LR, Thm. 2], not seen in full text). Hence (G_X) holds for every X, and Theorem A applies. ∎

## 8. A second proof of Theorem B

This proof uses Gleason's argument and replaces §5 and §6(b)–(f). It does not prove Theorem A, because it needs the nets (V, X, X′) for two directions X, X′ to be group nets, which is not a hypothesis of Theorem A.

**Known part.** Let n be a power of a prime p, and suppose that the 3-net (V, u, v) is a group net for all distinct u, v ∈ ℓ ∖ {V}. Then E(V, ℓ) ≠ 1. This is Gleason's argument (Gleason 1956, Thm. 2.5, original not seen in full text; see [D, 3.4.15(b)] and the proofs of [D, 3.4.21] and [B, Thm. 13.7.9], which are carried out with the flag (V, ℓ) fixed). In the notation of §1 it runs as follows.

Assume the hypothesis of Theorem B. As in §7, with (u, v) in place of (Z, X), every 3-net (V, u, v) is a group net. Fix Z, c₀, e as in §1, let X ≠ X′ be directions, A = 𝓛_X, B = 𝓛_{X′}, and write a_x = π^X_{c₀→x}, b_x = π^{X′}_{c₀→x}. Identify the X-lines with R through their points on c₀. The permutation a_x⁻¹ b_x sends the X-line through (c₀, r) to the X-line through the point where the X′-line through (c₀, r) meets the column x. So { a_x⁻¹ b_x : x a column } is the set 𝓛 of §1 for the 3-net (V, X, X′) (with X in the role of Z), and it is a group. Hence for all columns x, y there is a column z with a_x⁻¹ b_x a_y⁻¹ b_y = a_z⁻¹ b_z, that is, b_x a_y⁻¹ = a_x a_z⁻¹ b_z b_y⁻¹ ∈ AB. As x and y vary independently, BA ⊂ AB, so AB = BA is a group, and a p-group. The groups 𝓛_X, X ∈ ℓ ∖ {V, Z}, are therefore pairwise permutable p-groups; their product is a p-group and equals ⟨Π_all⟩. Its centre contains an element g ≠ 1, which commutes with Π_all and so is an elation with centre V and axis ℓ by [T, Lemma 1].

**New part (n = p³).** Let g be as above and z = g(0) ≠ 0. Since g commutes with λ^X_r, we have g(r) = g(λ^X_r(0)) = λ^X_r(z) = r ∗_X z for every direction X. So r + z + ½ κ_X(r, z) does not depend on X: **the map α = κ_X(·, z) does not depend on X.**

Suppose that at least two structures occur.

- (R, +) cyclic: impossible. (R, +) ≅ Z_{p²} × Z_p: contradiction as in §4.
- (R, +) = F_p³ and α ≠ 0: every direction is non-abelian and its centre is Im α. So only one centre W occurs.
- (R, +) = F_p³ and α = 0: z lies in the centre of every non-abelian direction, so again only one centre W = ⟨z⟩ occurs.

In the last two cases, two directions of different structure are either an abelian one and one with centre W, or two with centre W and different scalars; they share 𝒫(W) by Lemma 7(1), (2) and Lemma 6. Two directions with the same structure share 𝒫(W) through a direction with a different structure. So all directions share 𝒫(W), contradicting Lemma 5. Hence all directions have the same structure, and Π is (V, ℓ)-transitive as in §3. ∎

**Proof of the Remark in §0.** For n = p⁴, p ≥ 5, a Moufang loop of order p⁴ is a group [B, Thm. 42.3.8], so every 3-net (V, u, v) is a group net as in §7, and the known part above gives E(V, ℓ) ≠ 1. ∎

## 9. What is not reached

- The statement "n odd and UT(V; Z) for one pair ⇒ (V, ℓ)-transitive" for general odd order; and for order p³ the case in which some coordinate loop (R, ∗_X) is a left Bol loop that is not a group.
- The proof of Theorem A uses the order p³ in three places: (1) the groups have class at most 2 (Baer's correspondence, §1.2); (2) the classification of structures, in particular that centres are 1-dimensional (§1.3); (3) the counting in §5 and §6. Lemmas 5 and 6 and §1.4 hold in any odd order as long as all (R, ∗_X) are groups of class at most 2.
- For even order §1.2 is not available (½ and square roots). No argument with only two directions can work (see the 4-net of order 27 in [T, §9]): Lemma 5, §5 and §6(d), (e) use (P2), that is, all directions at once.

## 10. Relation to known results

- **Gleason's argument** ([D, 3.4.15(b)], proof of [D, 3.4.21], proof of [B, Thm. 13.7.9]): with the flag (V, ℓ) fixed, if all 3-nets (V, u, v), u, v ∈ ℓ ∖ {V}, are group nets and n is a prime power, then E(V, ℓ) ≠ 1. Under the hypothesis of Theorem B this applies directly (§8). It gives a nontrivial elation, not (V, ℓ)-transitivity.
- **[D, 3.4.16]** (attributed there to Kegel–Lüneburg 1963): Π is (V, ℓ)-transitive if and only if the groups attached to the nets (V, u, v) and (V, u, w) coincide for all u, v, w. This is the criterion used in §3.
- **[T, Lemma 1]** is a restatement of Gleason's lemma [D, 3.4.15(a)].
- **Moufang loops of order p³ are groups:** [B, Thm. 42.3.8]; [LR, Thm. 2] (not seen in full text; known to us from the introduction of arXiv:1509.05700: for odd primes p < q₁ < ⋯, Moufang loops of order p^k q₁^{k₁} ⋯ with k ≤ 3 and k_i ≤ 2 are associative). Order 81 is excluded: there are non-associative Moufang loops of order 3⁴ [B, Remark 42.3.4].
- **Global theorems.** The finite planes in which the corresponding condition holds for all flags are Desarguesian (Gleason; Lüneburg; Kegel–Lüneburg; [D, 3.4.21]). Kallaher (1968) assumes a condition on all ternary rings of the plane; we found no local version there.
- Not seen in full text: H. Lüneburg (1961) and O. H. Kegel and H. Lüneburg (1963) on the little Reidemeister condition; A. M. Gleason, Finite Fano planes (1956); M. Funk and P. T. Nagy, J. Geom. 48 (1993); Pickert, *Projektive Ebenen*; [LR].

## References

- [B] T. Banakh, *Linear Geometry and Algebra*, arXiv:2506.14060.
- [D] P. Dembowski, *Finite Geometries*, Springer, 1968.
- [LR] F. Leong and A. Rajah, Moufang loops of odd order p^α q₁² ⋯ q_n² r₁ ⋯ r_m, J. Algebra 190 (1997), 474–486. (Not seen in full text.)
- [T] `theorems.md` in the repository projective-planes-fano-free-lines-translation-lines: A local Bol-type condition: elations, and no Fano subplanes in odd order.
- A. M. Gleason, Finite Fano planes, Amer. J. Math. 78 (1956), 797–807. (Not seen in full text.)
