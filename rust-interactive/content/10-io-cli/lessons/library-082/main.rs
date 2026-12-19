use std::time::{Duration, UNIX_EPOCH};

fn main() {
    let earlier = UNIX_EPOCH + Duration::from_secs(5);
    let later = UNIX_EPOCH + Duration::from_secs(9);
    match later.duration_since(earlier) {
        Ok(duration) => println!("forward_s={}", duration.as_secs()),
        Err(error) => println!("forward_error_s={}", error.duration().as_secs()),
    }
    match earlier.duration_since(later) {
        Ok(duration) => println!("reverse_s={}", duration.as_secs()),
        Err(error) => println!("reverse_error_s={}", error.duration().as_secs()),
    }
}
