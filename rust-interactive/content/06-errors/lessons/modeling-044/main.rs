fn main() {
    let first: Result<i32, &str> = Ok(8);
    let second: Result<i32, &str> = Err("blocked");
    let third: Result<i32, &str> = Err("offline");
    println!("{:?}", first.ok());
    println!("{:?}", second.ok());
    println!("{:?}", third.err());
}
