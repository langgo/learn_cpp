use std::rc::Rc;
fn main(){
    let rc = Rc::new(String::from("owned"));
    let partner = Rc::clone(&rc);
    let watch = Rc::downgrade(&rc);
    let old = Rc::try_unwrap(rc).unwrap_err();
    drop(partner);
    let value = Rc::try_unwrap(old).unwrap();
    println!("taken={value}; weak={}", watch.upgrade().is_some());
}
