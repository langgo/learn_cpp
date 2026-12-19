#[cfg(test)]
mod tests {
    #[test]
    fn standard_test_unwinds() {
        let mut state = 0;
        let caught = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
            state = 1;
            panic!("controlled test panic");
        }));
        assert!(caught.is_err());
        assert_eq!(state,1);
        assert!(!cfg!(panic="abort"));
        println!("test_abort={} caught={} state={state}",cfg!(panic="abort"),caught.is_err());
    }
}
