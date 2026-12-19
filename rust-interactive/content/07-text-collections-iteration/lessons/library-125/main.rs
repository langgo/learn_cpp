fn main() {
    println!("{:?}", "42".parse::<i32>());
    println!("{:?}", " 42 ".parse::<i32>());
    println!("{:?}", "1_000".parse::<i32>());
    println!("{:?}", "99999999999".parse::<i32>());
    println!("{:?}", "3,5".parse::<f64>());
}
