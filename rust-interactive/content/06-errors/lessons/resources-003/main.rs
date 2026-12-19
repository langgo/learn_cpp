fn main() {
    let candidate = Some(9);
    let mut checks = 0;
    let result = candidate.filter(|value| {
        checks += 1;
        *value >= 10
    });
    println!("result={result:?}; checks={checks}");
}
