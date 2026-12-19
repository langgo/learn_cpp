fn main() {
    let output: Vec<i32> = [1, 2, 3, 4].into_iter().map(|value| {
        println!("visit={value}");
        value * 10
    }).skip(2).collect();
    println!("output={output:?}");
    let mut selected = [10, 20, 30, 40, 50].into_iter();
    println!("nth_first={:?} nth_second={:?} next={:?}", selected.nth(1), selected.nth(1), selected.next());
}
