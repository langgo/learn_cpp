struct Probe(u16);
impl Clone for Probe {
    fn clone(&self) -> Self { println!("clone_probe"); Self(self.0) }
}
use std::sync::Arc;
fn main(){
    let mut current = Arc::new(vec![2, 3]);
    Arc::make_mut(&mut current).push(4);
    let snapshot = Arc::clone(&current);
    Arc::make_mut(&mut current).push(7);
    println!("snapshot={snapshot:?} published={current:?}");
    let mut weak_only = Arc::new(Probe(5));
    let observer = Arc::downgrade(&weak_only);
    Arc::make_mut(&mut weak_only).0 = 8;
    println!("weak_upgrades={} value={}", observer.upgrade().is_some(), weak_only.0);
}
