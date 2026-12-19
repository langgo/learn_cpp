fn main() {
    let mut reversed = [1, 2, 3, 4].into_iter().rev();
    println!("front={:?}", reversed.next());
    println!("back={:?}", reversed.next_back());
    let rest: Vec<i32> = reversed.collect();
    println!("rest={rest:?}");
}
