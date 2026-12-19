fn main() {
    let values = [1, 3, 5];
    match values.binary_search(&4) {
        Ok(index) => println!("found_index={index}, value={}", values[index]),
        Err(index) => println!("insert_at={index}"),
    }
    let duplicates = [1, 3, 3, 5];
    if let Ok(index) = duplicates.binary_search(&3) {
        println!("duplicate_value={}", duplicates[index]);
    }
    let empty: [i32; 0] = [];
    println!("empty={:?}", empty.binary_search(&4));
}
