use std::sync::{Arc, Mutex};
use axum::{Router,body::{Body,to_bytes},extract::State,http::Request,routing::post};
use tower::ServiceExt;
#[derive(Clone)]
struct App { count: Arc<Mutex<u32>> }
async fn increment(State(state):State<App>)->String{
 let next = { let mut guard = state.count.lock().unwrap(); *guard += 1; *guard };
 tokio::task::yield_now().await;next.to_string()
}
#[tokio::main(flavor="current_thread")]
async fn main(){
 let state=App{count:Arc::new(Mutex::new(0))};let initial=*state.count.lock().unwrap();
 let app=Router::new().route("/count",post(increment)).with_state(state.clone());
 for _ in 0..2{let r=app.clone().oneshot(Request::post("/count").body(Body::empty()).unwrap()).await.unwrap();assert_eq!(r.status().as_u16(),200);let bytes=to_bytes(r.into_body(),64).await.unwrap();println!("response={}",std::str::from_utf8(&bytes).unwrap());}
 assert_eq!(*state.count.lock().unwrap(),initial+2);println!("count={}",*state.count.lock().unwrap());
}
