fn accumulate(state: &mut i32, value: i32) -> Option<i32> {
    if value == 0 { return None; }
    *state += value;
    Some(*state)
}
fn main() {
    let values = [1, 2, 0, 3];
    let mut scanned = values.into_iter().scan(0, accumulate);
    println!("scan={:?}", scanned.by_ref().collect::<Vec<_>>());
    println!("after={:?}", scanned.next());
    let mut fused = values.into_iter().scan(0, accumulate).fuse();
    println!("fused={:?}", fused.by_ref().collect::<Vec<_>>());
    println!("fused_after={:?}", fused.next());
    let mapped: Vec<_> = values.into_iter().filter_map(|value| if value != 0 { Some(value) } else { None }).collect();
    println!("mapped={mapped:?}");
}
