fn main() {
    let digits = [1, 2, 3];
    let number = digits.into_iter().fold(0, |acc, digit| acc * 10 + digit);
    let empty: [i32; 0] = [];
    let initial = empty.into_iter().fold(7, |acc, digit| acc * 10 + digit);
    println!("number={number}, empty={initial}");
}
