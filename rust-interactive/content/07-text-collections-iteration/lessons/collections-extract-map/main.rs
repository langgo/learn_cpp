use std::collections::HashMap;
fn main() {
    let mut jobs = HashMap::from([(1, true), (2, true), (3, true), (4, false)]);
    let claimed: Vec<_> = jobs.extract_if(|_, expired| *expired).take(2).collect();
    let still_expired = jobs.values().filter(|&&expired| expired).count();
    println!("claimed={} expired={still_expired} active={}", claimed.len(), jobs.len() - still_expired);
}
