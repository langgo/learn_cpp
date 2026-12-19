fn main() {
    let values = [2, 4, 0, 6];
    let mut iter = values.iter().copied();
    let mut seen = Vec::new();
    while let Some(x) = iter.next() && x > 0 {
        seen.push(x);
    }
    let rest: Vec<i32> = iter.collect();
    println!("seen={seen:?} rest={rest:?}");
}
