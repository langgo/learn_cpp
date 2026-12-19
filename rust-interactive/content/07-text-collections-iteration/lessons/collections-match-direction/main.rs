fn main() {
    let line = "组:::一::::末";
    let left: Vec<_> = line.match_indices("::").map(|(offset, _)| offset).collect();
    let right: Vec<_> = line.rmatch_indices("::").map(|(offset, _)| offset).collect();
    println!("left={left:?}; right={right:?}");
}
