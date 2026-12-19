#[cfg(test)]
mod tests {
    use std::cell::Cell;
    use std::panic::{catch_unwind, AssertUnwindSafe};
    struct Cleanup<'a>(&'a Cell<bool>);
    impl Drop for Cleanup<'_> { fn drop(&mut self) { self.0.set(true); } }
    #[test]
    fn standard_test_unwinds() {
        let cleaned = Cell::new(false);
        let caught = catch_unwind(AssertUnwindSafe(|| {
            let _cleanup = Cleanup(&cleaned);
            panic!("controlled test panic");
        }));
        assert!(caught.is_err() && cleaned.get());
        assert!(!cfg!(panic = "abort"));
        println!("test_abort={} caught={} cleaned={}", cfg!(panic = "abort"), caught.is_err(), cleaned.get());
    }
}
