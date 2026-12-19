use axum::{Router,body::{Body,to_bytes},http::Request,routing::get};
use tower::ServiceExt;
#[tokio::main(flavor="current_thread")]
async fn main(){let dynamic=get(||async{"task"});let create=get(||async{"new form"});let a=Router::new().route("/tasks/{id}",dynamic.clone()).route("/tasks/new",create.clone());let b=Router::new().route("/tasks/new",create).route("/tasks/{id}",dynamic);
for (name,app,path) in [("dynamic-first",&a,"/tasks/new"),("static-first",&b,"/tasks/new"),("static-first",&b,"/tasks/9"),("static-first",&b,"/tasks/new/")]{let r=app.clone().oneshot(Request::get(path).body(Body::empty()).unwrap()).await.unwrap();let status=r.status().as_u16();let bytes=to_bytes(r.into_body(),64).await.unwrap();println!("{name} {path} {status} {:?}",std::str::from_utf8(&bytes).unwrap());}}
