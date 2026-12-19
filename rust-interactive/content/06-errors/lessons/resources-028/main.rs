fn main() {
    let mut assertions = 0;
    let mut debug_checks = 0;
    assert!({ assertions += 1; true });
    debug_assert!({ debug_checks += 1; true });
    println!("assert calls={assertions}; debug calls={debug_checks}");
}
