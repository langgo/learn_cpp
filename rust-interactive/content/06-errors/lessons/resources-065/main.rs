fn detail(available: u32) -> String {
    println!("preparing message");
    format!("need 2, have {available}")
}

fn main() {
    let available = 2;
    assert!(available >= 2, "{}", detail(available));
    println!("stock checked");
}
