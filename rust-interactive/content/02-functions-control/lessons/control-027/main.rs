fn main() {
    let mut open_count = 0;
    let mut closed_count = 0;
    for _ in 1..3 { open_count += 1; }
    for _ in 1..=3 { closed_count += 1; }
    println!("open={open_count} closed={closed_count}");
}
