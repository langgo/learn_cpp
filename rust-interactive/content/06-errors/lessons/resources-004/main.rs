fn main() {
    let value = Some(7);
    let mut calls = 0;
    let result = value.ok_or_else(|| {
        calls += 1;
        "missing"
    });
    println!("result={result:?}; calls={calls}");
}
