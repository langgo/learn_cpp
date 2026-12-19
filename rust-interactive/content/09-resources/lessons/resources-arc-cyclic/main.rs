use std::sync::{Arc,Weak};
struct Registry { name:&'static str, probe:Weak<Registry> }
fn main(){
    let registry=Arc::new_cyclic(|probe|{
        println!("during={}",probe.upgrade().is_some());
        Registry{name:"jobs",probe:probe.clone()}
    });
    let probe=registry.probe.clone();
    println!("after={:?}",probe.upgrade().map(|owner|owner.name));
    drop(registry);
    println!("released={}",probe.upgrade().is_some());
}
