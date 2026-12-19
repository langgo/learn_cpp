fn main() {
    let items = ["a", "b", "c"];
    let (first, rest) = items.split_first().unwrap();
    println!("first={first} rest={rest:?}");
    let (last, before) = items.split_last().unwrap();
    println!("last={last} before={before:?}");
    let single = ["only"];
    let (head, tail) = single.split_first().unwrap();
    println!("head={head} empty={}", tail.is_empty());
    let empty: [&str; 0] = [];
    println!("empty_none={}", empty.split_first().is_none());
}
