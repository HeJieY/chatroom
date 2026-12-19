#pragma once
/**
 * @file etcd.hpp
 * @author HeJieY (2145381080@qq.com)
 * @brief 这是对etcd的二次封装 
 * @version 0.1
 * @date 2026-12-19
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <cstdint>
#include<etcd/Client.hpp>
#include<etcd/KeepAlive.hpp>
#include<etcd/Response.hpp>
#include<etcd/Watcher.hpp>
#include<etcd/Value.hpp>
#include <functional>
#include <memory>
#include"common/logger.hpp"
//服务器注册类
class Registry {
public:
    Registry(const std::string& host)
    //KeepALive是一个后台自动续租的对象,启动后会启动一个线程进行续租,直到析构或者cancel才停止续租
        :_client(make_shared<etcd::Client>(host))
        ,_keep_alive(_client->leasekeepalive(3).get())
        ,_lease_id(_keep_alive->Lease()) {}
    ~Registry() {
        _keep_alive->Cancel();
    }
    bool registry(const std::string& key,const std::string& val) {
        //put是由子线程异步的的而get是同步的
        auto resp = _client->put(key,val,_lease_id).get();//get返回的是服务器返回给程序的回复
        if(resp.is_ok() == false) {
            LOG_ERROR("Add date error:{}\n",resp.error_message());
            return false;
        }
        return true;
    }
private:
    std::shared_ptr<etcd::Client> _client;
    std::shared_ptr<etcd::KeepAlive> _keep_alive;
    uint64_t _lease_id;
};


class Discover {
public:
    using Notify_CallBack = std::function<void(std::string,std::string)>;
    Discover(const std::string& host,const std::string& basedir,const Notify_CallBack& put_cb,const Notify_CallBack& del_cb) 
        :_client(make_shared<etcd::Client>(host))
        ,_put_cb(put_cb),_del_cb(del_cb) {
            auto resp = _client->ls(basedir).get();
            if(resp.is_ok() == false) {
                LOG_ERROR("Get service information error{}\n",resp.error_code());
            }
            int sz = resp.keys().size();
            for(int i = 0;i < sz;i++) {
                LOG_INFO("{}can provide {} service\n",resp.value(i).as_string(),resp.key(i));
                if(_put_cb) _put_cb(resp.key(i),resp.value(i).as_string());
            }
            _watcher = std::make_shared<etcd::Watcher>(*_client.get(),basedir,std::bind(&Discover::callback,this,std::placeholders::_1),true);    
    }
    ~Discover() {
        if (_watcher) { _watcher->Cancel(); _watcher.reset(); }
    }
    void callback(const etcd::Response& resp) {
        if(resp.is_ok() == false) {
            LOG_ERROR("Get a error response:{}\n",resp.error_code());
            return;
        }
        for(auto const& ev : resp.events()) {
            if(ev.event_type() == etcd::Event::EventType::PUT) {
                if(_put_cb) _put_cb(ev.kv().key(),ev.kv().as_string());
                LOG_INFO("Service is online{}-{}",ev.kv().key(),ev.kv().as_string());
            }else if(ev.event_type() == etcd::Event::EventType::DELETE_) {
                if(_del_cb) _del_cb(ev.prev_kv().key(),ev.prev_kv().as_string());
                LOG_INFO("Service is offline{}-{}\n",ev.prev_kv().key(),ev.prev_kv().as_string());
            }
        }
    }
private:
    std::shared_ptr<etcd::Client> _client;
    std::shared_ptr<etcd::Watcher> _watcher;
    Notify_CallBack _put_cb;
    Notify_CallBack _del_cb;
};