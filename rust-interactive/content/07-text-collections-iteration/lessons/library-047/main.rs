fn main() {
    let numbers = vec![2, 3];
    let doubled: Vec<i32> = numbers.iter().map(|value| *value * 2).collect();
    println!("doubled={doubled:?}, numbers={numbers:?}");
    let words = vec![String::from("rust"), String::from("go")];
    let owned: Vec<String> = words.into_iter().map(|mut word| {
        word.push_str("!");
        word
    }).collect();
    println!("owned={owned:?}");
}
