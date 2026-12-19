fn main() {
    let values = [Some(2), None, Some(3)];
    let converted: Vec<i32> = values.into_iter().filter_map(|item| {
        match item {
            Some(value) => Some(value * 10),
            None => None,
        }
    }).collect();
    println!("converted={converted:?}");
}
