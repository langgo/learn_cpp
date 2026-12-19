fn main() {
    let first: Result<i32, &str> = Ok(4);
    let mut calls = 0;
    let result = first.and_then(|value| {
        calls += 1;
        if value > 0 { Ok(value * 3) } else { Err("nonpositive") }
    });
    println!("result={result:?}; calls={calls}");

}
