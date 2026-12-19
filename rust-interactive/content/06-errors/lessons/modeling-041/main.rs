fn main() {
    let success: Result<u32, &str> = Ok(5);
    let failure: Result<u32, &str> = Err("denied");
    println!("{:?}", success);
    println!("{:?}", failure);
}
