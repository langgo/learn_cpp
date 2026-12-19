fn main() {
    let items = [Some(1), None, Some(3)];
    let result: Option<Vec<i32>> = items.into_iter().map(|item| {
        println!("visit={item:?}");
        item
    }).collect();
    println!("result={result:?}");
    let empty: [Option<i32>; 0] = [];
    let empty_result: Option<Vec<i32>> = empty.into_iter().collect();
    println!("empty={empty_result:?}");
}
