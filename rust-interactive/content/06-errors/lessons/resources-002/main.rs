fn main() {
    let first = Some(8);
    let mut calls = 0;
    let result = first.and_then(|value| {
        calls += 1;
        if value % 2 == 0 { Some(value / 2) } else { None }
    });
    println!("result={result:?}; calls={calls}");
}
